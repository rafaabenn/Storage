# Resultats des benchmarks (moyennes)

Genere par `scripts/plot_benchmarks.py` a partir de `results/benchmarks.txt` : moyenne de **8 execution(s)**, chacune etant elle-meme la moyenne de 5 repetitions. Temps en millisecondes.

## 1 000 capteurs

| Operation | MapStorage (ms) | HashStorage (ms) | Rapport Map / Hash |
|---|---:|---:|---:|
| B01 Insertion | 0.2340 | 0.3156 | 0.74 |
| B02 Recherche exacte | 0.0693 | 0.0503 | 1.38 |
| B03 Suppression | 0.1093 | 0.0867 | 1.26 |
| B04 Parcours complet | 0.1104 | 0.4245 | 0.26 |
| B05 Recherche par intervalle | 0.1442 | 2.0743 | 0.07 |

## 10 000 capteurs

| Operation | MapStorage (ms) | HashStorage (ms) | Rapport Map / Hash |
|---|---:|---:|---:|
| B01 Insertion | 2.2381 | 2.1412 | 1.05 |
| B02 Recherche exacte | 1.2562 | 0.4740 | 2.65 |
| B03 Suppression | 1.2349 | 0.7794 | 1.58 |
| B04 Parcours complet | 1.5373 | 3.4899 | 0.44 |
| B05 Recherche par intervalle | 0.5985 | 11.9325 | 0.05 |

## 100 000 capteurs

| Operation | MapStorage (ms) | HashStorage (ms) | Rapport Map / Hash |
|---|---:|---:|---:|
| B01 Insertion | 22.5115 | 22.4758 | 1.00 |
| B02 Recherche exacte | 10.7060 | 4.6805 | 2.29 |
| B03 Suppression | 11.7005 | 8.7183 | 1.34 |
| B04 Parcours complet | 16.3833 | 39.1285 | 0.42 |
| B05 Recherche par intervalle | 8.1822 | 402.4374 | 0.02 |

## Croissance entre 1 000 et 100 000 capteurs (x100 elements)

Facteur = temps(100k) / temps(1k). Attendu pour O(n) : environ 100 ; pour O(n log n) : environ 167 ; un facteur superieur traduit aussi les effets de cache.

| Operation | MapStorage | HashStorage |
|---|---:|---:|
| B01 Insertion | x96 | x71 |
| B02 Recherche exacte | x155 | x93 |
| B03 Suppression | x107 | x101 |
| B04 Parcours complet | x148 | x92 |
| B05 Recherche par intervalle | x57 | x194 |

## B06 : cout du Decorator

| Taille | Operation | Stockage | Sans (ms) | Avec (ms) | Surcout |
|---:|---|---|---:|---:|---:|
| 1000 | Insertion | MapStorage | 0.2179 | 0.3682 | +69.0 % |
| 1000 | Insertion | HashStorage | 0.2399 | 0.4434 | +84.8 % |
| 1000 | Recherche | MapStorage | 0.0918 | 0.1982 | +115.9 % |
| 1000 | Recherche | HashStorage | 0.0488 | 0.1996 | +308.7 % |
| 1000 | Modification | MapStorage | 0.2421 | 0.3599 | +48.7 % |
| 1000 | Modification | HashStorage | 0.1378 | 0.2852 | +107.0 % |
| 1000 | Suppression | MapStorage | 0.1105 | 0.2397 | +116.9 % |
| 1000 | Suppression | HashStorage | 0.0797 | 0.2159 | +170.8 % |
| 10000 | Insertion | MapStorage | 1.7281 | 3.3777 | +95.5 % |
| 10000 | Insertion | HashStorage | 1.9550 | 3.6075 | +84.5 % |
| 10000 | Recherche | MapStorage | 0.8500 | 2.4428 | +187.4 % |
| 10000 | Recherche | HashStorage | 0.5277 | 2.1846 | +313.9 % |
| 10000 | Modification | MapStorage | 1.6678 | 3.4024 | +104.0 % |
| 10000 | Modification | HashStorage | 1.2566 | 3.3961 | +170.3 % |
| 10000 | Suppression | MapStorage | 1.0132 | 3.2544 | +221.2 % |
| 10000 | Suppression | HashStorage | 0.7207 | 2.3075 | +220.2 % |
| 100000 | Insertion | MapStorage | 16.4927 | 37.2992 | +126.2 % |
| 100000 | Insertion | HashStorage | 18.5862 | 34.7388 | +86.9 % |
| 100000 | Recherche | MapStorage | 9.2233 | 23.3570 | +153.2 % |
| 100000 | Recherche | HashStorage | 4.2242 | 17.4644 | +313.4 % |
| 100000 | Modification | MapStorage | 14.6955 | 28.4619 | +93.7 % |
| 100000 | Modification | HashStorage | 12.4598 | 22.9609 | +84.3 % |
| 100000 | Suppression | MapStorage | 10.6679 | 24.8742 | +133.2 % |
| 100000 | Suppression | HashStorage | 7.6074 | 21.1766 | +178.4 % |
