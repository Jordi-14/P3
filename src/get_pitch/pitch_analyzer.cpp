/// @file
#include "pitch_analyzer.h"
#include <algorithm>
#include <cmath>
using namespace std;
namespace upc {
PitchAnalyzer::PitchAnalyzer(unsigned int length, unsigned int rate, Window type,
                             float min_f0, float max_f0, float threshold)
  : frameLen(length), samplingFreq(rate), rmaxnorm_threshold_(threshold) {
  set_f0_range(min_f0, max_f0);
  set_window(type);
}
void PitchAnalyzer::set_window(Window type) {
  window.assign(frameLen, 1);
  if (type == HAMMING && frameLen > 1)
    for (unsigned int i=0; i<frameLen; ++i)
      window[i] = .54F - .46F*cosf(2*3.14159265358979323846F*i/(frameLen-1));
}
void PitchAnalyzer::set_f0_range(float min_f0, float max_f0) {
  npitch_min = max(2U, (unsigned int)(samplingFreq/max_f0));
  npitch_max = min(frameLen/2, 1+(unsigned int)(samplingFreq/min_f0));
}
void PitchAnalyzer::set_voicing(float power, float r1, float zcr) {
  power_threshold=power; r1_threshold=r1; zcr_threshold=zcr;
}
void PitchAnalyzer::autocorrelation(const vector<float> &x, vector<float> &r) const {
  for (unsigned int lag=0; lag<r.size(); ++lag) {
    r[lag]=0;
    for (unsigned int n=0; n<x.size()-lag; ++n) r[lag] += x[n]*x[n+lag];
  }
  if (r[0]==0) r[0]=1e-10F;
}
PitchFeatures PitchAnalyzer::analyze(const vector<float> &input) const {
  PitchFeatures f;
  if (input.size()!=frameLen || npitch_max<=npitch_min || frameLen<3) return f;
  for (unsigned int i=1; i<frameLen; ++i)
    if ((input[i]<0)!=(input[i-1]<0)) f.zcr += 1;
  f.zcr /= frameLen-1;
  vector<float> x(input), r(npitch_max);
  for (unsigned int i=0; i<frameLen; ++i) x[i] *= window[i];
  autocorrelation(x,r);
  f.lag = max_element(r.begin()+npitch_min,r.end())-r.begin();
  f.pot=10*log10(r[0]); f.r1=r[1]/r[0]; f.rmax=r[f.lag]/r[0];
  double aa=0,bb=0,ab=0;
  for (unsigned int i=0; i+f.lag<frameLen; ++i) {
    aa+=double(x[i])*x[i]; bb+=double(x[i+f.lag])*x[i+f.lag]; ab+=double(x[i])*x[i+f.lag];
  }
  f.nccf=ab/sqrt(aa*bb+1e-30);
  f.f0=float(samplingFreq)/f.lag;
  return f;
}
bool PitchAnalyzer::unvoiced(const PitchFeatures &f) const {
  return f.lag==0 || f.pot<power_threshold || f.r1<r1_threshold ||
         f.rmax<=rmaxnorm_threshold_ || f.zcr>zcr_threshold;
}
float PitchAnalyzer::operator()(const vector<float> &x) const {
  if (x.size()!=frameLen) return -1;
  PitchFeatures f=analyze(x);
  return unvoiced(f)?0:f.f0;
}
float PitchAnalyzer::operator()(const float *x,unsigned int n) const {
  if(n!=frameLen) return -1;
  return operator()(vector<float>(x,x+n));
}
float PitchAnalyzer::operator()(vector<float>::const_iterator a,vector<float>::const_iterator b) const {
  if(b-a!=frameLen) return -1;
  return operator()(vector<float>(a,b));
}
}
