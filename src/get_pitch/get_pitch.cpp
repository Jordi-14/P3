/// @file

#include <iostream>
#include <fstream>
#include <string.h>
#include <errno.h>
#include <cmath>
#include <exception>
#include <stdexcept>
#include <string>

#include "wavfile_mono.h"
#include "pitch_analyzer.h"

#include "docopt.h"

#define FRAME_LEN   0.030 /* 30 ms. */
#define FRAME_SHIFT 0.015 /* 15 ms. */

using namespace std;
using namespace upc;

static const char USAGE[] = R"(
get_pitch - Pitch Estimator 

Usage:
    get_pitch [options] <input-wav> <output-txt>
    get_pitch (-h | --help)
    get_pitch --version

Options:
    -m, --rmaxnorm=FLOAT  Llindar del màxim normalitzat [default: 0.4]
    --power=FLOAT        Potència mínima, 10 log10(sum x²) [default: -1000]
    --r1=FLOAT           Correlació mínima de retard 1 [default: -1]
    --zcr=FLOAT          Fracció màxima de canvis de signe [default: 1]
    --window=TYPE        rect o hamming [default: rect]
    --min-f0=FLOAT       Límit inferior en Hz [default: 50]
    --max-f0=FLOAT       Límit superior en Hz [default: 500]
    --features=FILE      Desa els indicadors en un TSV
    -h, --help  Show this screen
    --version   Show the version of the project

Arguments:
    input-wav   Wave file with the audio signal
    output-txt  Output file: ASCII file with the result of the estimation:
                    - One line per frame with the estimated f0
                    - If considered unvoiced, f0 must be set to f0 = 0
)";

int main(int argc, const char *argv[]) {
    std::map<std::string, docopt::value> args = docopt::docopt(USAGE,
        {argv + 1, argv + argc},	// array of arguments, without the program name
        true,    // show help if requested
        "2.0");  // version string

	std::string input_wav = args["<input-wav>"].asString();
	std::string output_txt = args["<output-txt>"].asString();

  float threshold, power, r1, zcr, min_f0, max_f0;
  string window_type=args["--window"].asString();
  auto number = [&](const string &name, float lo, float hi) {
    string value=args[name].asString(); size_t end;
    float f=stof(value,&end);
    if(end!=value.size() || !isfinite(f) || f<lo || f>hi)
      throw invalid_argument(name);
    return f;
  };
  try {
    threshold=number("--rmaxnorm",0,1); power=number("--power",-1000,1000);
    r1=number("--r1",-1,1); zcr=number("--zcr",0,1);
    min_f0=number("--min-f0",20,2000); max_f0=number("--max-f0",20,10000);
    if(min_f0>=max_f0 || (window_type!="rect" && window_type!="hamming"))
      throw invalid_argument("rang o finestra");
  } catch (const exception &e) {
    cerr << "Paràmetres incorrectes: " << e.what() << '\n'; return 1;
  }

  // Read input sound file
  unsigned int rate;
  vector<float> x;
  if (readwav_mono(input_wav, rate, x) != 0) {
    cerr << "Error reading input file " << input_wav << " (" << strerror(errno) << ")\n";
    return -2;
  }

  int n_len = rate * FRAME_LEN;
  int n_shift = rate * FRAME_SHIFT;

  if(n_len<4 || n_shift<1 || x.size()<=size_t(n_len)) {
    cerr << "L'àudio ha de tenir més de 30 ms.\n"; return 2;
  }
  PitchAnalyzer analyzer(n_len,rate,window_type=="rect"?PitchAnalyzer::RECT:PitchAnalyzer::HAMMING,
                         min_f0,max_f0,threshold);
  analyzer.set_voicing(power,r1,zcr);
  ofstream features;
  if(args["--features"]) {
    features.open(args["--features"].asString());
    if(!features) { cerr << "No es pot escriure el TSV.\n"; return 3; }
    features << "time\tpot\tr1\trmax\tzcr\tnccf\tf0\tlag\n";
  }
  vector<float> f0;
  for(size_t start=0; start+size_t(n_len)<x.size(); start+=n_shift) {
    PitchFeatures f=analyzer.analyze(vector<float>(x.begin()+start,x.begin()+start+n_len));
    f0.push_back(analyzer.unvoiced(f)?0:f.f0);
    if(features) features << (start+n_len/2.)/rate << '\t' << f.pot << '\t' << f.r1
      << '\t' << f.rmax << '\t' << f.zcr << '\t' << f.nccf << '\t' << f.f0 << '\t' << f.lag << '\n';
  }

  // Write f0 contour into the output file
  ofstream os(output_txt);
  if (!os.good()) {
    cerr << "Error writing output file " << output_txt << " (" << strerror(errno) << ")\n";
    return -3;
  }

  os << 0 << '\n'; //pitch at t=0
  for (float f : f0)
    os << f << '\n';
  os << 0 << '\n';//pitch at t=Dur

  return 0;
}
