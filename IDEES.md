# Idees per provar

Ja tenim la base i el llindar configurable. Els resultats són a [CLASSE.md](CLASSE.md).

Ja hem provat els indicadors, paràbola, finestres, DC, nivell, passa-baixos, clipping, mediana, octaves, buits, delmat, AMDF, cepstrum i FFT.

La [matriu completa](resultats/combinacions.csv) té 512 combinacions i les proves extra. Cada fila diu les opcions i els llindars. Per als cinc canvis de preprocessat s'ajusten els llindars; després es comparen les 16 combinacions de paràbola i postprocessat. El guanyador es torna a ajustar amb el postprocessat actiu. No s'han optimitzat tots els valors de totes les files.

| Prova | Millor TOTAL de la prova |
|---|---:|
| Sense preprocessat | 91.68 % |
| Passa-baixos 400 Hz | 92.24 % |
| DC + nivell + passa-baixos | 92.31 % |
| AMDF | 92.13 % |
| Cepstrum | 89.80 % |
| Delmat | 92.26 % |
| Regla amb afinament local | 92.41 % |

La mediana curta ajuda, però Hamming i clipping no sempre. La FFT calcula la mateixa autocorrelació més ràpid: no és una millora de score. Els resultats són de train; falta comprovar el classificador amb gravacions separades.
