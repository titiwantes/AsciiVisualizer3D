# AsciiVisualizer3D

AsciiVisualizer3D est un projet en C qui affiche des formes 3D (cube, tore) en utilisant des caractères ASCII dans la console. Les objets tournent en temps réel avec une simulation de perspective simple.

![Démo](assets/gif.gif)

## Fonctionnalités

- Rendu ASCII de formes géométriques 3D.
- Simulation de rotation et de perspective.
- Tampon de profondeur pour gérer la visibilité des objets.
- Support des formes telles que cube et tore.
- Éclairage de Phong (ambiant, diffus, spéculaire) calculé à partir des normales des surfaces.
- Adaptation automatique à la taille du terminal, même en cours d'exécution.

## Commandes

| Touche         | Action                        |
| -------------- | ----------------------------- |
| `Espace`       | Mettre en pause / reprendre   |
| `q` / `Ctrl+C` | Quitter                       |

## Prérequis

Assurez-vous d'avoir un compilateur C (comme GCC) et `make` installés sur votre machine (Linux ou autre système POSIX).

## Compilation et Exécution

1. Clonez le dépôt et accédez au répertoire :

   ```bash
   git clone https://github.com/votre-utilisateur/AsciiVisualizer3D.git
   cd AsciiVisualizer3D
   ```

2. Compilez le projet :

   ```bash
   make
   ```

3. Exécutez l'application :

   ```bash
   ./build/AsciiVisualizer3D
   ```

   Ou directement `make run`.

4. Nettoyez les fichiers compilés :

   ```bash
   make clean
   ```
