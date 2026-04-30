# WordGlow

WordGlow est un projet personnel de reproduction DIY d’une horloge de type QLOCKTWO, affichant l’heure en toutes lettres françaises sur une grille de LEDs.

Cette version sert à tester toute la logique d’affichage sur ordinateur avant le montage réel du matériel.

## Objectif du projet

L’objectif final est de créer une horloge compacte utilisant :

- un ESP32 DevKit ;
- des LEDs adressables WS2812B ;
- une matrice de 11 × 10 caractères ;
- 4 points lumineux pour les minutes intermédiaires ;
- un module RTC DS3231 pour l’heure réelle ;
- un boîtier imprimé en 3D.

## État actuel

Cette version correspond à la phase de simulation logicielle.

Elle permet de valider :

- la compilation du projet avec PlatformIO ;
- l’exécution sur ESP32 virtuel via Wokwi ;
- l’affichage de l’heure en français ;
- les paliers de 5 minutes ;
- les 4 points de minutes intermédiaires ;
- les boutons de test : +1 min, +5 min, +1 heure, luminosité et mode démo ;
- des easter eggs affichés uniquement à certaines heures exactes.

## Structure du projet

```text
WordGlow/
├─ platformio.ini
├─ wokwi.toml
├─ diagram.json
└─ src/
   └─ main.cpp
```

## Grille de lettres

La grille utilisée est une matrice de 11 colonnes par 10 lignes.

```text
ILCESTLDEUX
QUATRETROIS
NEUFUNESEPT
HUITSIXCINQ
MIDIXMINUIT
ONZEBHEURES
MOINSILEDIX
ETTQUARTZOG
VINGTCINQDU
ETBDEMIEROE
```

Version tabulaire :

| Ligne | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|----|----|
| 1 | I | L | C | E | S | T | L | D | E | U | X |
| 2 | Q | U | A | T | R | E | T | R | O | I | S |
| 3 | N | E | U | F | U | N | E | S | E | P | T |
| 4 | H | U | I | T | S | I | X | C | I | N | Q |
| 5 | M | I | D | I | X | M | I | N | U | I | T |
| 6 | O | N | Z | E | B | H | E | U | R | E | S |
| 7 | M | O | I | N | S | I | L | E | D | I | X |
| 8 | E | T | T | Q | U | A | R | T | Z | O | G |
| 9 | V | I | N | G | T | C | I | N | Q | D | U |
| 10 | E | T | B | D | E | M | I | E | R | O | E |

## Affichage de l’heure

L’horloge affiche l’heure en français par paliers de 5 minutes.

Exemples :

```text
07:00 → IL EST SEPT HEURES
07:05 → IL EST SEPT HEURES CINQ
07:10 → IL EST SEPT HEURES DIX
07:15 → IL EST SEPT HEURES ET QUART
07:20 → IL EST SEPT HEURES VINGT
07:25 → IL EST SEPT HEURES VINGT CINQ
07:30 → IL EST SEPT HEURES ET DEMIE
07:35 → IL EST HUIT HEURES MOINS VINGT CINQ
07:40 → IL EST HUIT HEURES MOINS VINGT
07:45 → IL EST HUIT HEURES MOINS LE QUART
07:50 → IL EST HUIT HEURES MOINS DIX
07:55 → IL EST HUIT HEURES MOINS CINQ
```

Les minutes intermédiaires sont affichées avec 4 points lumineux :

```text
07:01 → 1 point
07:02 → 2 points
07:03 → 3 points
07:04 → 4 points
```

## Easter eggs

Des messages spéciaux s’affichent uniquement à certaines heures exactes.

Ils remplacent l’affichage normal uniquement lorsque les minutes valent `00`.

Par exemple :

```text
08:00 → CAFE
08:01 → IL EST HUIT HEURES + 1 point
08:07 → IL EST HUIT HEURES CINQ + 2 points
```


| Heure | Message |
|---|---|
| 08:00 | CAFE |
| 10:00 | CLOPE |
| 12:00 | MIAM |
| 14:00 | SIESTE |
| 16:00 | TAZ |
| 18:00 | BIERE |
| 20:00 | BOUBOURSSE |
| 22:00 | BEDODO |


Les coordonnées sont données au format :

```text
ligne / colonne
```

| Heure | Message | Coordonnées |
|---|---|---|
| 08:00 | CAFE | 1/3, 2/3, 3/4, 3/7 |
| 10:00 | CLOPE | 1/3, 1/7, 2/9, 3/10, 6/10 |
| 12:00 | MIAM | 5/6, 7/6, 8/6, 10/6 |
| 14:00 | SIESTE | 2/11, 4/9, 6/7, 7/5, 8/3, 10/1 |
| 16:00 | TAZ | 8/3, 8/6, 8/9 |
| 18:00 | BIERE | 10/3, 10/7, 10/8, 10/9, 10/11 |
| 20:00 | BOUBOURSSE | 10/3, 10/10, 9/11, 6/5, 6/1, 5/9, 2/8, 4/5, 1/5, 1/4 |
| 22:00 | BEDODO | 6/5, 7/8, 7/9, 8/10, 9/10, 10/10 |


`v0.2` — Grille modifiée et easter eggs fonctionnels en simulation.
