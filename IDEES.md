# Idees per provar

Ja tenim la base i el llindar configurable. Els resultats són a [CLASSE.md](CLASSE.md).

Proves pendents:

- Fet: combinar potència, `r1norm` i `rmaxnorm`. Passem de 86,65 % a 90,79 % sobre train. ZCR no millora aquesta prova.
- Afinar el pic amb interpolació parabòlica.
- Comparar rectangular i Hamming, ajustant els llindars.
- Treure la mitjana i normalitzar el nivell.
- Filtre passa-baixos i center clipping.
- Mediana curta, salts d’octava i buits d’un bloc.
- Comparar AMDF i cepstrum.
- Calcular l’autocorrelació amb FFT.
- Deixar el classificador après per al final.

Primer provarem els canvis per separat i després algunes combinacions. Guardarem també les proves que empitjorin. Els resultats de `train` no garanteixen el mateix resultat amb àudios nous.
