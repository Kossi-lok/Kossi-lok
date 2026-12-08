# Pneus

- **Durée**: 2 périodes + travail à la maison

## Le marquage des pneus

Les pneus de véhicules sont marqués selon un standard international à unités mixtes : le [DOT Code](https://en.wikipedia.org/wiki/Tire_code). Ce code de marquage des pneus, volontairement simplifié pour ce travail, est le suivant :

![](tire.svg)

On peut y lire:

```text
P215/65R15
-    -- --
|---  |  |
| |   |  '-- Diamètre de la jante en pouces
| |   '----- Rapport en pour cent entre la hauteur
| |          du flanc et la largeur du pneu
| '--------- Largeur du pneu en millimètres
'----------- Passenger Car (voiture avec des passagers)
```

## Cahier des charges

Réalisez un programme permettant de saisir en arguments :

1. Une caractéristique de pneu (*i.e.* `P215/65R15`)
2. Une distance exprimée en kilomètres (*i.e.* `12.54`)

Ce programme doit calculer et afficher sous forme de tableau :

1. Le diamètre de la roue en centimètres.
2. Le périmètre de la roue en mètres.
3. Le nombre de révolutions par kilomètres.
4. Le nombre de révolutions totales pour la distance fournie.

> **Attention** à la conversion des unités !

### Affichage

L'affichage doit être dynamique. C'est-à-dire que la largeur du tableau varie en fonction de la taille des éléments affichés.

```text
$ ./tire P999/99R99 99999999999999
┌─────────────┬────────────────────────┐
│ Diameter    │              449.26 cm │
│ Perimeter   │               14.11 m  │
│ Revs/km     │               70.9     │
├─────────────┼────────────────────────┤
│ Revolutions │ 7085172709550051.00    │
└─────────────┴────────────────────────┘
```

```text
$ ./tire P10/10R9 0.001
┌─────────────┬────────────┐
│ Diameter    │   23.06 cm │
│ Perimeter   │    0.72 m  │
│ Revs/km     │ 1380.4     │
├─────────────┼────────────┤
│ Revolutions │    1.38    │
└─────────────┴────────────┘
```

La distance est optionnelle. Si elle est omise, le nombre total de révolutions n'est pas affiché :

```text
./tire P225/55R15
┌─────────────┬───────────┐
│ Diameter    │  62.85 cm │
│ Perimeter   │   1.97 m  │
│ Revs/km     │ 506.5     │
└─────────────┴───────────┘
```

Le tableau utilise les [Box-drawing characters](https://en.wikipedia.org/wiki/Box-drawing_character) Unicode. Vous pouvez reprendre les caractères de ce fichier [README.md](README.md).

Veillez également à l'alignement du séparateur décimal et au nombre de décimales visibles.

### Code d'erreur

Le programme retourne les statuts de sortie donnés par la table suivante :

| Statues de sortie | Description                               |
| ---------------- | ----------------------------------------- |
| 0                | Le programme s'est terminé correctement   |
| 1                | Mauvais marquage de pneu                  |
| 2                | Pas assez d'arguments                     |
| 3                | Trop d'arguments                          |
| 4                | Mauvaise lecture de la distance parcourue |

## Style de code

Rappelez-vous, la première qualité d'un code outre son aspect fonctionnel est qu'il doit être lisible par d'autres développeurs :

- le *scope* des variables doit être réduit au minimum ;
- le nom des variables doit être parlant et non ambigu ;
- le mot clé `const` sera utilisé pour indiquer qu'une variable n'est pas destinée à être modifiée dans la suite de l'exécution ;
- les constantes littérales seront documentées.

La ligne suivante démontre un mauvais exemple de code. En effet, l'abrégé `diam` demeure ambigu et pourrait ainsi pourrait faire référence soit au diamètre de la roue, soit à celui de la jante. Il n'est pas clair à quelles variables s'appliquent les constantes littérales, et quelle est la construction logique du calcul.

```c
const double diam = wheel * 0.02540 + 2 * width / 1000.0 * ratio / 100.;
```

Une convention de nommage souvent utilisée est de suffixer les variables avec leurs unités correspondantes : `foo_inches`, `foo_meters`... Afin de réduire le nommage, on peut définir que si absente, l'unité est l'unité SI correspondante. Donc `width` serait exprimé en mètres et `weight` en kilogrammes. Dans ce cas, un commentaire en tête de programme expliquant cette convention peut être utile au développeur qui découvrirait le code.

Le choix des noms est également important, n'hésitez pas à utiliser un vocabulaire varié et précis : `pneu` (*tire*), `jante` (*rim*), `flanc` (*sidewall*). En cas de doute, le dictionnaire et *Google Translate* sont de bons alliés.

Voici l'exemple ci-dessus remanié pour accroître sa lisibilité :

```c
const double rim_diamter = rim_diameter_inches * 0.02540;
const double tire_width = tire_width_mm / 1000.0;
const double tire_sidewall = tire_width * (ratio_percent / 100.0);
const double wheel_diameter = rim_diameter + 2 * tire_sidewall;
```

Selon les cas, vous pourriez également considérer que certaines constantes littérales telles que `0.02540` demeurent ambiguës. Il peut valoir la peine de les documenter préférablement avec une constante supplémentaire :

```c
const double inch_to_meters = 2.54e-3;
```

C'est à vous de choisir l'optimal entre lisibilité et précision. L'exemple suivant est certes très précis, mais il perd en lisibilité :

```c
const double inches_to_millimeters = 25.4 // https://en.wikipedia.org/wiki/Inch
const double millimeters_to_meters = 1 / 1000.0
const double inches_to_meters = inches_to_millimeters * millimeters_to_meters;
const double rim_diamter = rim_diameter_inches * inches_to_meters;
const double tire_width = tire_width_mm * millimeters_to_meters;
const double percent_to_factor = 1 / 100.0;
const double tire_sidewall = tire_width * (ratio_percent * percent_to_factor);
const double sidewall_to_sidewalls = 2.0;
const double wheel_diameter = rim_diameter + sidewall_to_sidewalls * tire_sidewall;
```

Enfin, n'oublions pas de mentionner que dans les exemples donnés certaines variables sont temporaires comme `rim_diameter`. Elles ne sont utilisées que sur quelques lignes de code, mais leur visibilité est garantie jusqu'à la fin de la fonction en cours d'exécution, et rien ne renseigne le lecteur qu'aucune de ces variables n'est utilisée plus loin dans l'exécution. L'objectif est alors d'explicitement réduire le *scope* de ces variables en utilisant un bloc :

```c
const double wheel_diameter;
{
    const double rim_diamter = rim_diameter_inches * 0.02540;
    const double tire_width = tire_width_mm / 1000.0;
    const double tire_sidewall = tire_width * (ratio_percent / 100.0);
    wheel_diameter = rim_diameter + 2 * tire_sidewall;
}
```

Plus tard dans le cours, nous verrons les [fonctions](https://heig-tin-info.github.io/handout/content/functions.html) qui aident à réduire encore mieux la visibilité des variables intermédiaires :

```c
const double wheel_diameter = compute_wheel_diameter(tire_width, rim_inches, ratio_percent);
```

Cette quête visant à cloisonner le code en unités fonctionnelles est nommée l'[encapsulation](https://fr.wikipedia.org/wiki/Encapsulation_(programmation))

## Simplicité du programme

Le programme dans son ensemble, avec ses commentaires, fera autour de 60±10 lignes de code. Si votre programme est beaucoup plus long, c'est qu'il y a moyen de l'améliorer.

## Taille du tableau dynamique

Pour ajuster la taille du tableau dynamiquement, voici un exemple avec des macros qui pourrait vous être utile :

```c
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#define REPEAT(A, N) { for(int i = 0; i < (N); i++) printf(A); }
#define DIGITS(A) (int)(1 + log10(A))

int main() {
    double u = 334201.192;
    int digits = DIGITS(u);
    REPEAT("*", digits);
    printf(" (%d)\n", digits);
    assert(digits == 6);
}
```

La première permet de répéter une chaîne de caractère. La seconde retourne le nombre de chiffres de la partie entière d'un nombre.

```text
               <---> Taille ajustée dynamiquement
┌─────────────┬────────────┐
│ Diameter    │   12.00 cm │
│ Perimeter   │    0.00 m  │
│ Revs/km     │ 1234.0     │ < Ici une seule décimale
├─────────────┼────────────┤
│ Revolutions │   12.00    │
└─────────────┴────────────┘
                    ^ Position du point décimal
```

Indication : utilisez le modificateur `*` dans `printf`.

## Tests

Les tests utilisent le paquet Python `baygon` et ils sont décrits dans le fichier `tests.yml`. Pour exécuter les tests, utilisez `make test`.

Il se peut qu'au préalable vous deviez installer `baygon` et `python` :

```console
sudo apt install python3 python3-pip
sudo pip3 install baygon
```

## Travail d'approfondissement (facultatif)

### Affichage de l'aide et de la version

Les options suivantes seraient considérées :

- `--help` affiche l'aide et termine le programme ;
- `--version` affiche l'auteur et la version puis termine le programme.

### Flexibilité des arguments

Les informations fournies peuvent être données dans n'importe quel sens. C'est-à-dire `./tire P225/55R17 12.5` et `./tire 12.5 P225/55R17` devrait donner le même résultat.

### Lecture avec expressions régulières

Dans la pratique, il est rare d'utiliser `scanf` pour décoder une chaîne de caractère complexe. Les [expressions régulières](https://fr.wikipedia.org/wiki/Expression_r%C3%A9guli%C3%A8re) sont un outil puissant pour ce type d'opérations. Un exemple est donné [ici](https://gist.github.com/yves-chevallier/510490cb2f428a3e17d4f7f5b8e849e8). Il n'est pas nécessaire de comprendre tous les détails, mais simplement de l'utiliser. Ce [lien](https://regex101.com/r/GaflbZ/2) donne plus d'information sur l'expression régulière utilisée.
