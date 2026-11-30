**F1 Réaction Challenge - Description du projet**

F1 Réaction Challenge est un jeu de réflexes inspiré des départs de Formule 1 : l'Arduino fait jouer et chronomètre, la Raspberry Pi analyse les résultats et décide de la suite du jeu.

***Le déroulement d'une partie***
1.	Identification : le joueur badge sa carte RFID.
2.	Évaluation : un départ F1. Les 5 feux s'allument un par un puis s'éteignent d'un coup ; le joueur appuie le plus vite possible.
3.	Analyse : la Raspberry Pi estime le niveau du joueur.
4.	Suite du jeu : la Raspberry Pi choisit les jeux suivants et leur difficulté selon ce niveau et le mode.
5.	Fin : score final, puis classement (compétition) ou bilan de progression (entraînement).

***Les jeux***

| Jeu | Principe | Ce qu'il mesure | Ce qui le rend plus dur |
| :--- | :---: | ---: | ---: |
| Départ F1 | Les 5 LED s'allument une par une puis s'éteignent d'un coup. On appuie sur le bouton le plus vite possible. | les réflexes | délai aléatoire plus large |
| Virage | 4 LED . Chaque couleur correspond à une direction a où il faut tourner le joystick. | la prise de décision et les réflexes | 4 directions au lieu de 2, temps limite plus court |
| Drapeaux | Couleur verte : on appuie vite. Couleur jaune ou rouge : on ne fait rien. | reflexes et prise de décision | plus de drapeaux pièges, affichage plus bref |
| Trajectoire | Une couleur tourne sur LED Ring ; on la suit avec le joystick sans décrocher. | la précision | cible plus rapide, changements de sens, tolérance plus faible |
|Chrono 10 s | L’afficheur 4 chiffres compte les secondes. On appuie sur le bouton pile quand il atteint 10s. |	La perception du temps et la précision | l'affichage s'éteint au bout de quelques secondes (il faut compter dans sa tête), durée cible qui change (7 s, 12 s…)|

***Qui fait quoi***
•	Arduino : fait tourner les jeux, allume les LED, chronomètre à la milliseconde, lit les cartes et envoie les mesures à la Pi en I2C.
•	Raspberry Pi (edge) : estime le niveau du joueur, choisit les jeux suivants et leur difficulté, applique les pénalités, fait le classement et affiche sur l’écran.
Les calculs et les décisions se font sur la Pi : l'Arduino n'a pas assez de mémoire pour l'historique des joueurs, et la décision doit tomber avant le jeu suivant, même sans Internet.

***Comment on évalue le joueur***
L'Arduino mesure, la Raspberry Pi calcule le niveau.
1. Les mesures (Arduino) l’évaluation se fait sur x départs F1. Pour chacun, l'Arduino relève :
• le temps de réaction : le chrono (Timer1) démarre quand les feux s'éteignent et s'arrête à l'appui sur le bouton, détecté par interruption ;
• les faux départs : appui avant l'extinction des feux ;
• le délai aléatoire utilisé avant l'extinction.
Ces données partent vers la Pi, avec l'identifiant de la carte du joueur.
2. Les calculs (Raspberry Pi) à partir des x départs, la Pi calcule :
• le temps moyen et le meilleur temps ;
• la régularité (écart entre les temps) ;
• le nombre de faux départs et d'anticipations (réaction sous 100 ms, impossible pour un humain).
3. La note et le classement – Chaque jeu joué donne une note au joueur. Selon cette note, la Raspberry Pi applique des pénalités ou augmente la difficulté du jeu suivant. À la fin de la partie, la moyenne de toutes les notes donne le score final, qui sert à classer le joueur.

***Matériel nécessaire***
| Composant | Rôle | 
| :--- | :---: | 
| Arduino Uno | fait jouer et chronomètre |
| Raspberry Pi | analyse et décide | 
| Lecteur RFID 125 kHz + cartes | identifie le joueur | 
| Bouton | bouton de réaction | 
| Joystick | jeux de direction et de trajectoire | 
| LED Ring | feux de départ, cibles, drapeaux | 
| Afficheur 4 chiffres | temps de réaction et score | 
| 5 LED Rouges | Jeux de départ F1 | 
| LED RGB | Jeux drapeaux | 