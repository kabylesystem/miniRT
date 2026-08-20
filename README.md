# miniRT

Ray tracer en C (norme 42, MiniLibX) : sphères, plans, cylindres, lumière ambiante et diffuse, ombres portées, caméra libre, et un mini-jeu de tir contre des monstres assemblés avec ces trois primitives.

## Lancer

```
make
./miniRT scenes/demo.rt
```

| Touche | Effet |
|---|---|
| Z Q S D (ou W A S D), E / C | se déplacer, monter / descendre |
| Flèches, ou M puis la souris | regarder |
| G | lancer une partie (arène conseillée : `scenes/arena.rt`) |
| Clic / Espace | tirer |
| TAB | menu : taille des monstres, vitesse, qualité, taille de fenêtre |
| ESC | quitter |

## Bonus

```
make bonus
./miniRT scenes/bonus_lights.rt
```

Reflets spéculaires (Blinn-Phong), damier sur les plans, lumières multiples et colorées, rendu sur 8 threads (autorisé par le sujet uniquement en bonus : le binaire mandatory ne contient aucun appel pthread).

## Tests

```
bash tests/run_tests.sh
```

Compilation et flags, relink, norminette, fonctions externes, 28 fichiers de scène invalides, scènes valides, bonus.

## Documentation

`docs/miniRT_soutenance.pdf` : le dossier complet (maths, parsing, moteur, boucle de jeu, bonus, questions pièges, carte des fichiers).
