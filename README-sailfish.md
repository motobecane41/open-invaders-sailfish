# Open Invaders pour Sailfish OS

Adaptation du [paquet Debian 0.3-10](https://packages.debian.org/sid/games/open-invaders)
de Darryl LeCount. Les sept correctifs Debian de debian/patches/series sont
déjà appliqués. La version 0.3-2 du RPM utilise sa propre numérotation.

## Jeu

Tiens le téléphone horizontalement, haut du téléphone à gauche.
Appuie sur OK à l’écran de titre, puis sur OK pour lancer la partie.
Les flèches verticales sélectionnent une entrée du menu. Les flèches
horizontales modifient une valeur.

En partie, maintiens la flèche gauche ou droite pour déplacer le canon.
Le tir repart automatiquement dès que le projectile précédent disparaît.
Le bouton II met en pause et × abandonne la partie. Les réglages et records
sont dans ~/.local/share/org.openinvaders/open-invaders/.openinvaders/.
Le clavier virtuel pour les initiales et la reconfiguration tactile des
touches ne sont pas inclus.

## Difficulté

Le plafond des tirs ennemis simultanés augmente au fil des 14 vagues.
Il passe de 2 à 5 en Chicken, de 3 à 7 en Easy, de 4 à 17 en Medium,
de 7 à 20 en Hard et de 12 à 25 en Insane. À partir de Medium,
les huit derniers ennemis conservent ensemble au moins un quart de la
cadence de tir initiale à nombre égal de projectiles disponibles.

## Sources et compilation

- Allegro 4.4.3.1 dessine dans un tampon mémoire 800 × 600 en RGB565.
- SDL2 assure l’affichage en paysage, le tactile et la sortie audio.
- DUMB 0.9.3 lit les modules MOD. Le pilote src/sdl_audio.c utilise le
  mixeur d’Allegro pour les modules et les bruitages.
- Le lanceur déclare uniquement la permission Audio sous Sailjail.

Les sources des deux bibliothèques sont incluses. Utiliser
`sfdk -c target=SailfishOS-5.1.0.11-aarch64 build` dans ce dossier.
Lancer `make clean` avant un changement d’architecture ou une modification
des bibliothèques. Le script ./deploy.sh compile, installe et lance le RPM
sur le téléphone désigné par PHONE ou .phone. Les icônes et les symboles
des touches sont générés par artwork.py avec Pillow et DejaVu Sans.

Licences dans COPYING, debian/copyright, allegro/docs/src/license._tx et
dumb/licence.txt. Les sources Debian des bibliothèques sont disponibles
dans [allegro4.4](https://deb.debian.org/debian/pool/main/a/allegro4.4/)
et [libdumb](https://deb.debian.org/debian/pool/main/libd/libdumb/).
