# Seguiment de la classe

## Llindar de sonoritat

La funció `unvoiced()` mira `rmaxnorm`, que és l’autocorrelació del candidat de pitch dividida per `r[0]`. Si supera el llindar, retornem `false`: el bloc es considera sonor. Si no el supera, retornem `true` i el pitch de sortida és zero.

Hem compilat amb `make release` i hem passat les 50 gravacions amb `run_get_pitch`.

| Llindar | Sord classificat com a sonor | Sonor classificat com a sord | Errors grossos de pitch | TOTAL |
|---|---:|---:|---:|---:|
| 0,4 | 11,20 % | 8,86 % | 1,53 % | 86,65 % |
| 0,5 | 5,71 % | 17,04 % | 0,75 % | **87,21 %** |
| 0,6 | 2,85 % | 28,83 % | 0,41 % | **84,09 %** |

El 0,5 reprodueix el resultat que es veu a la captura de classe. Amb 0,6 demanem una correlació més alta: marquem menys blocs sords com a sonors, però perdem més blocs sonors. Per això baixa el TOTAL, tot i que baixen alguns errors.

Ara el llindar és un paràmetre del constructor, amb **0,4** per defecte, com a la nova captura de classe. Es guarda al membre privat `rmaxnorm_threshold_` i `unvoiced()` el fa servir en lloc del nombre fix. Els `.f0` actuals corresponen a 0,4.

Per passar-hi un altre valor des del codi:

```cpp
PitchAnalyzer analyzer(n_len, rate, PitchAnalyzer::RECT, 50, 500, 0.5F);
```

Cal una coma després de `max_F0 = MAX_F0` perquè hi ha un altre paràmetre. En aquell pas encara no hi havia opció de línia de comandes; ara l’hem afegit com s’explica a continuació. Hem comprovat que passar-hi 0,6 reprodueix la mateixa sortida de `prueba.wav` que abans de parametritzar el llindar.

Els resums són a [classe_llindar_0.4.txt](resultats/classe_llindar_0.4.txt), [classe_llindar_0.5.txt](resultats/classe_llindar_0.5.txt) i [classe_llindar_0.6.txt](resultats/classe_llindar_0.6.txt).

Aquesta és una primera comparació, no la configuració final de la pràctica. Encara falten les gràfiques, la comparació amb WaveSurfer i la resta de proves.

## Llindar des de la línia de comandes

Ara puc escriure el llindar sense tocar el C++:

```sh
get_pitch --rmaxnorm=0.5 prueba.wav /tmp/prueba_05.f0
get_pitch -m 0.6 prueba.wav /tmp/prueba_06.f0
```

L’opció es llegeix amb `docopt_cpp`, es comprova que sigui un nombre entre 0 i 1 i es passa al constructor. Si no escric res, continua fent servir 0,4.

El script també passa les opcions al programa:

```sh
run_get_pitch --rmaxnorm=0.5
run_get_pitch -m 0.6
run_get_pitch
```

He repetit les tres proves. Donen els mateixos TOTAL: 87,21 %, 84,09 % i 86,65 %, respectivament. Amb el valor per defecte, els 50 fitxers `.f0` són idèntics als d’abans d’afegir la CLI. També he comprovat que rebutgi nombres mal escrits, `nan` i valors fora de l’interval, sense escriure damunt de la sortida.

Aquest canvi facilita les proves; encara no millora l’estimació.
