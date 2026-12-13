# Proves de P3

## Punt de partida

Ja tinc l’autocorrelació, la cerca del màxim i la decisió de sonoritat amb `rmaxnorm`. Les primeres proves i les comandes són a [CLASSE.md](CLASSE.md).

El llindar ara es pot canviar amb `--rmaxnorm`, però el resultat per defecte continua sent el mateix: 86,65 % amb 0,4. El millor dels tres valors provats és 0,5, amb 87,21 %.

## Què vull provar després

| Prova | Què vull mirar |
|---|---|
| Potència i `r1norm` juntament amb `rmaxnorm` | Si ajuden a decidir millor entre sonor i sord |
| Afinar el pic amb una paràbola | Si baixa l’error fi sense canviar les decisions de sonoritat |
| Finestra rectangular i Hamming | Quina va millor després d’ajustar els llindars de cadascuna |
| Treure la mitjana i normalitzar el nivell | Si els llindars depenen menys del volum de la gravació |
| Filtre passa-baixos | Si ajuda a trobar el període sense perdre informació útil |
| Center clipping | Si facilita la cerca del període i què passa amb la veu fluixa |
| Mediana curta | Si corregeix salts aïllats sense modificar massa la corba |
| Corregir salts d’octava i buits d’un bloc | Si podem arreglar errors locals amb les trames veïnes |
| AMDF i cepstrum | Comparar altres maneres de trobar el període |
| Autocorrelació amb FFT | Si calcula el mateix més de pressa |
| Classificador de sonoritat après | Ho deixo per al final: primer vull tenir una regla de llindars que pugui comparar |

Això és una llista de proves, no de millores ja fetes. Cada canvi s’ha de comprovar amb l’avaluador. Si empitjora, conservaré el resultat de la prova i no l’activaré per defecte.

## Com les compararé

Començaré canviant una cosa cada vegada. Després miraré algunes combinacions, perquè una tècnica pot necessitar altres llindars per funcionar bé.

Quan canviï el càlcul de potència, indicaré si faig servir una suma o una mitjana. Els llindars en dB no són directament intercanviables entre aquestes dues formes.

Les puntuacions de `pitch_db/train` són de desenvolupament. Per a les opcions més complexes caldrà separar gravacions per ajustar-les i comprovar-les, i no barrejar les referències amb l’entrada del detector.
