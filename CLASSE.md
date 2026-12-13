# Proves de classe

Calculem l’autocorrelació, busquem el màxim dins del rang de pitch i comparem `r[lag]/r[0]` amb un llindar. Si no el supera, el bloc es considera sord i el pitch és zero.

## Resultats sobre les 50 gravacions

| Llindar | Sord → sonor | Sonor → sord | Errors grossos | TOTAL |
|---|---:|---:|---:|---:|
| 0,4 | 11,20 % | 8,86 % | 1,53 % | 86,65 % |
| 0,5 | 5,71 % | 17,04 % | 0,75 % | **87,21 %** |
| 0,6 | 2,85 % | 28,83 % | 0,41 % | 84,09 % |

Amb un llindar més alt hi ha menys falsos sonors, però perdem més blocs sonors. Dels valors provats, 0,5 dona el millor TOTAL. En aquesta primera versió el valor per defecte era 0,4. Ara `--preset=base` permet recuperar-la.

## Execució

El llindar es passa al constructor i es pot canviar amb `docopt_cpp`, sense recompilar:

```sh
make release
get_pitch --preset=base --rmaxnorm=0.5 prueba.wav /tmp/prueba.f0
run_get_pitch --preset=base --rmaxnorm=0.5
```

La CLI reprodueix els resultats anteriors i rebutja valors invàlids. Els resums són a `resultats/classe_llindar_*.txt` i les comprovacions a [prova_cli.txt](resultats/prova_cli.txt).

## Afegim els altres indicadors

Amb `--power=-18.125 --r1=0.4875 --rmaxnorm=0.3925` obtenim 90,79 %. La cerca comença amb valors aproximats i va reduint el pas. El resum és a [llindars.csv](resultats/llindars.csv). La potència és `10 log10(sum x²)`, sense dividir per la mida del bloc. `--features=fitxer.tsv` desa els indicadors cada 15 ms.

La versió final i els resultats nous estan explicats al README. Aquests apunts són les primeres proves de classe.
