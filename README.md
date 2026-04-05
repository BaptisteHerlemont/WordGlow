Le but est de faire une horloge avec des lettres  sous forme de LED pour indiquer l'heure suivant ce schéma : 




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


Avec des LED blanches, et un contour soit bois soit métal et un petit controleur pour gérer cela 

environ 45x45 cm avec la zone lettre 40x40 

110 lettres au total 

système ESP32 

LED SK6812 white 

tension de 5v

2 boutons poussoirs au dos : H+ qui avance l'heure , et M+ qui avance les minutes 

Le tout géré en C++
