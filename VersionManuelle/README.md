# 🕹️ VersionManuelle - SAÉ S1.01

> Implémentation interactive du jeu **Sokoban** en langage **C**.  
> Le joueur contrôle Sokoban au clavier en temps réel.

---

## 🎯 Objectif

Pousser toutes les caisses (`$`) sur les cibles (`.`) du plateau en un minimum
de déplacements. La partie est gagnée quand chaque caisse repose sur une cible.

---

## ✨ Fonctionnalités

### Version 1

- Chargement d'un plateau depuis un fichier `.sok`
- Affichage du plateau avec un entête d'informations
- Déplacements de Sokoban en temps réel (sans touche Entrée)
- Comptage des déplacements effectués
- Redémarrage de la partie (`r`)
- Abandon avec sauvegarde optionnelle de la partie (`.sok`)

### Version 2 *(extension)*

- **Zoom / Dézoom** du plateau (touches `+` / `-`, échelles 1 à 3)
- **Mémorisation** de tous les déplacements effectués
- **Annulation** du dernier déplacement (touche `u` - *undo*)
- **Sauvegarde** de l'historique des déplacements dans un fichier `.dep`
  en fin de partie (victoire ou abandon)

---

## ⌨️ Contrôles

| Touche | Action |
|--------|--------|
| `q`    | Déplacer Sokoban à **gauche** |
| `z`    | Déplacer Sokoban vers le **haut** |
| `s`    | Déplacer Sokoban vers le **bas** |
| `d`    | Déplacer Sokoban à **droite** |
| `u`    | **Annuler** le dernier déplacement *(v2)* |
| `+`    | **Zoomer** l'affichage *(v2)* |
| `-`    | **Dézoomer** l'affichage *(v2)* |
| `r`    | **Recommencer** la partie depuis le début |
| `x`    | **Abandonner** la partie |

---

## 🗂️ Format des fichiers

### Fichier `.sok` (plateau)

Grille de **12×12 caractères** représentant le plateau :

| Symbole | Signification |
|---------|---------------|
| `#`     | Mur |
| `$`     | Caisse |
| `.`     | Cible |
| `@`     | Sokoban |
| `*`     | Caisse sur une cible |
| `+`     | Sokoban sur une cible |
| ` `     | Case vide |

**Exemple d'affichage à l'écran :**

```
 ####
### ####
# $    #
# #  #$ #
# . .#@ #
#########
```

### Fichier `.dep` (déplacements) *(v2)*

Suite de caractères représentant l'historique d'une partie :

| Symbole | Signification |
|---------|---------------|
| `g`     | Sokoban seul → gauche |
| `h`     | Sokoban seul → haut |
| `b`     | Sokoban seul → bas |
| `d`     | Sokoban seul → droite |
| `G`     | Sokoban + caisse → gauche |
| `H`     | Sokoban + caisse → haut |
| `B`     | Sokoban + caisse → bas |
| `D`     | Sokoban + caisse → droite |

---

## 🔧 Compilation & Exécution

```bash
gcc -Wall -o sokoban main.c
./sokoban
```

> **Bibliothèques requises :** `<termios.h>`, `<unistd.h>`, `<fcntl.h>`

Au lancement, le programme demande le nom d'un fichier `.sok` à charger.

---

## 🏗️ Architecture du code

Le programme est organisé autour des fonctions suivantes :

| Fonction | Rôle |
|----------|------|
| `afficher_entete(…)` | Efface l'écran et affiche les infos joueur |
| `afficher_plateau(…)` | Affiche le plateau de jeu (avec zoom en v2) |
| `deplacer(…)` | Effectue le déplacement de Sokoban (et d'une caisse si besoin) |
| `gagne(…)` | Retourne `true` si toutes les caisses sont sur une cible |
| `charger_partie(…)` | Lit un fichier `.sok` et initialise le tableau 2D |
| `enregistrer_partie(…)` | Sauvegarde le tableau 2D dans un fichier `.sok` |
| `enregistrer_deplacements(…)` | Sauvegarde l'historique dans un fichier `.dep` *(v2)* |

### Types définis

```c
typedef char t_plateau[12][12];          // Plateau 12x12
typedef char t_tabDeplacement[NB_MAX];   // Historique des déplacements (v2)
```

---

## 📐 Conventions de codage

| Règle | Détail |
|-------|--------|
| Variables | `camelCase` (pas de noms d'une seule lettre, sauf `i`, `j`, `x`, `y`) |
| Constantes | `SNAKE_CASE_MAJUSCULES` |
| Fonctions | `snake_case` |
| Longueur de ligne | 80 caractères max |
| Longueur de fonction | 60 lignes max |
| Indentations | 5 niveaux max |
| Espaces | Autour des opérateurs, sauf après `(` et avant `)` |

---

## 📁 Voir aussi

- [VersionAutomatique](../VersionAutomatique/) - Jeu autonome d'une partie
- [README global](../README.md)
