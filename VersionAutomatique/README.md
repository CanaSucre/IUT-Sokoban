# 🤖 VersionAutomatique - SAÉ S1.02

> Jeu de **Sokoban autonome** en langage **C**.  
> Le programme rejoue automatiquement une partie à partir d'un fichier de
> déplacements, et peut en optimiser la suite.

---

## 🎯 Objectif

À partir d'un plateau `.sok` et d'une suite de déplacements `.dep`, le programme
rejoue la partie pas à pas, détermine si la suite constitue une solution valide,
puis (v2) en supprime les séquences inutiles.

---

## ✨ Fonctionnalités

### Version 1

- Chargement d'un plateau (`.sok`) et d'une suite de déplacements (`.dep`)
- Rejeu animé : chaque déplacement est affiché à l'écran avec une pause
  de **250 ms** entre chaque coup
- Détection automatique de **victoire** ou d'**échec** en fin de lecture
- Affichage du bilan avec le nombre total de déplacements

### Version 2 *(extension)*

- Suppression des **déplacements non joués** (coup impossible, ex. mur devant
  Sokoban)
- Suppression des **séquences inutiles** : suites de déplacements sans caisse
  bougée qui ramènent Sokoban à son point de départ
- Affichage comparatif : longueur initiale vs longueur après optimisation
- Sauvegarde optionnelle de la suite optimisée dans un nouveau fichier `.dep`

---

## 💬 Exemple de bilan

**Partie réussie (v1) :**
```
La suite de déplacements <fichier.dep> est bien une solution pour
la partie <fichier.sok>.
Elle contient 42 déplacements.
```

**Partie réussie avec optimisation (v2) :**
```
La suite <fichier.dep> est bien une solution pour le tableau <fichier.sok>.
Elle contient initialement 99 caractères.
Après optimisation elle contient 42 caractères.
Souhaitez-vous l'enregistrer (O/N) ?
```

**Partie échouée :**
```
La suite de déplacements <fichier.dep> N'EST PAS une solution pour
la partie <fichier.sok>.
```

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

### Fichier `.dep` (déplacements)

Suite de caractères représentant une séquence de coups :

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

> **Note :** `toupper()` / `tolower()` (bibliothèque `<ctype.h>`) sont utilisées
> pour normaliser la casse lors du traitement.

---

## 🔧 Compilation & Exécution

```bash
gcc -Wall -o sokoban_auto main.c
./sokoban_auto
```

> **Bibliothèques requises :** `<unistd.h>` (pour `usleep`), `<ctype.h>`

Au lancement, le programme demande successivement :
1. Le nom du fichier `.sok` (plateau)
2. Le nom du fichier `.dep` (suite de déplacements)

---

## ⏱️ Gestion de la pause

La fonction `usleep(250000)` interrompt l'exécution **250 ms** entre chaque
déplacement afin que l'animation soit lisible à l'écran.

```c
usleep(250000);  // 250 000 microsecondes = 0,25 seconde
```

---

## 🏗️ Architecture du code

| Fonction | Rôle |
|----------|------|
| `charger_partie(…)` | Lit un fichier `.sok` → initialise le tableau 2D |
| `charger_deplacements(…)` | Lit un fichier `.dep` → initialise le tableau 1D |
| `afficher_plateau(…)` | Affiche l'état courant du plateau |
| `deplacer(…)` | Applique un déplacement au plateau |
| `gagne(…)` | Retourne `true` si toutes les caisses sont sur une cible |
| `supprimer_inutiles(…)` | Optimise la suite de déplacements *(v2)* |
| `enregistrer_deplacements(…)` | Sauvegarde la suite dans un fichier `.dep` *(v2)* |

### Types définis

```c
typedef char t_plateau[12][12];          // Plateau 12x12
typedef char t_tabDeplacement[NB_MAX];   // Suite de déplacements
```

---

## 🧹 Optimisation (v2)

### Déplacement non joué
Un déplacement est dit *non joué* si le coup est **impossible** à exécuter
(mur ou caisse non poussable devant Sokoban). Il peut être retiré de la suite
sans changer le résultat.

### Séquence inutile
Une séquence est dite *inutile* si elle **ne déplace aucune caisse** et
**ramène Sokoban à sa position de départ**. L'état du jeu étant identique avant
et après, la séquence n'apporte rien.

**Exemple :** dans la suite `dDhhdgDb`, la sous-suite `dg` est inutile car
`dDhhDb` produit exactement le même état final.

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

- [VersionManuelle](../VersionManuelle/) - Jeu interactif piloté par le joueur
- [README global](../README.md)
