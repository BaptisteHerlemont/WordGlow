



|   | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|----|----|
| 1 | I | L | N | E | S | T | O | D | E | U  | X  |
| 2 | Q | U | A | T | R | E | T | R | O | I  | S  |
| 3 | N | E | U | F | U | N | E | S | E | P  | T  |
| 4 | H | U | I | T | S | I | X | C | I | N  | Q  |
| 5 | M | I | D | I | X | M | I | N | U | I  | T  |
| 6 | O | N | Z | E | R | H | E | U | R | E  | S  |
| 7 | M | O | I | N | S | O | L | E | D | I  | X  |
| 8 | E | T | R | Q | U | A | R | T | P | M  | D  |
| 9 | V | I | N | G | T | C | I | N | Q | O  | U  |
|10 | E | T | S | D | E | M | I | E | P | A  | M  |



L’objectif est de créer une horloge compacte utilisant :

- un ESP32 DevKit ;
- des LEDs adressables WS2812B ;
- une matrice de 11 × 10 caractères ;
- 4 points lumineux pour les minutes intermédiaires ;
- un module RTC DS3231 pour l’heure réelle ;
- un boîtier imprimé en 3D.

## État actuel

Cette version correspond à la phase de test logiciel avant achat et branchement du matériel.

Elle permet de valider en simulation :

- la compilation du projet avec PlatformIO ;
- l’exécution sur ESP32 virtuel via Wokwi ;
- l’affichage des mots français selon l’heure ;
- les paliers de 5 minutes ;
- les 4 points de minutes intermédiaires ;
- les boutons de test : +1 min, +5 min, +1 heure, luminosité et mode démo.

