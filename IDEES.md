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

La mediana curta ajuda, però Hamming i clipping no sempre. La FFT calcula la mateixa autocorrelació més ràpid: no és una millora de score. Els resultats de la matriu són de train.

També hem provat una regressió logística per decidir sonor/sord. Fa servir els indicadors del bloc i dos blocs a cada costat. El pitch continua sortint de l'autocorrelació.

| Classificador (amb mediana 3) | Train | Validació per gravacions |
|---|---:|---:|
| Només el bloc actual | 92,73 % | 92,64 % |
| Un bloc a cada costat | 93,76 % | 93,72 % |
| Dos blocs a cada costat | **93,94 %** | **93,76 %** |

Separem els WAVs en cinc grups. La mitjana, l'escala i els pesos s'aprenen sense els WAVs que s'avaluen. La regularització es tria amb una separació interior. El tall, clipping i context també s'han triat mirant la validació, així que aquesta taxa és orientativa; no és el test cec ni una separació per parlants.

La [cerca del preprocessat](resultats/cerca_preprocessat.json) comença a 400 Hz i clipping 0,25. Mou els valors i redueix els passos quan no millora. Acaba a 175 Hz i 0,2875. L'[afinament del període](resultats/afinament.json) es va provar amb el perfil inicial de 400 Hz. No millora prou per canviar els 10 ms a la versió final.

Idees de l'enunciat: indicadors, finestres, filtres, clipping, mediana, delmat, AMDF i cepstrum. Altres proves: DC, nivell, paràbola, FFT, octaves, buits i classificador. Tot es pot repetir amb els scripts de `scripts/`; les opcions exactes queden als resultats.

En combinar el classificador amb la mediana hem trobat un cas al revés: sense mediana dona **94,41 %** a train i **94,18 %** a validació. Amb la regla senzilla la mediana sí que ajudava. També hem provat de filtrar només salts grans, però no supera deixar-la desactivada. La comparació és a [mediana_model.json](resultats/mediana_model.json). Aquesta és la configuració final.

També hem combinat els altres mètodes amb el model, octaves i buits: [resultats](resultats/metodes_model.json). AMDF, cepstrum, Hamming i delmat no el superen. DC i nivell pràcticament empaten (94,19 % davant de 94,18 %); ens quedem amb menys passos.

La matriu en una imatge (0 = desactivat, 1 = activat):

![Matriu de combinacions](img/matriu.png)
