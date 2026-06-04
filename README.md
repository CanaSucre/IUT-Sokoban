# 🎮 Sokoban - SAÉ S1 · IUT de Lannion

> Projet réalisé dans le cadre des SAÉ1.01 et 1.02 du Semestre 1 du BUT Informatique.  
> Implémentation du jeu **Sokoban** en langage **C**, en mode non graphique.

---

## 📁 Structure du dépôt

```
.
├── VersionManuelle/       # SAÉ S1.01 - Jeu interactif (piloté par le joueur)
│   └── README.md
├── VersionAutomatique/    # SAÉ S1.02 - Jeu autonome (piloté par un fichier)
│   └── README.md
└── README.md              # Ce fichier
```

---

## 📦 Les deux projets

### 🕹️ [VersionManuelle](./VersionManuelle/) - SAÉ S1.01

Programme interactif où **le joueur contrôle Sokoban** au clavier.  
Le joueur charge une partie depuis un fichier `.sok`, déplace Sokoban pour pousser
les caisses sur les cibles, et peut sauvegarder ou abandonner la partie.

**Fonctionnalités principales :**
- Chargement et affichage d'un plateau `.sok`
- Déplacements en temps réel (sans validation Entrée)
- Zoom / dézoom de l'affichage (échelle 1 à 3)
- Annulation du dernier déplacement (*undo*)
- Sauvegarde de la partie et de l'historique des déplacements

---

### 🤖 [VersionAutomatique](./VersionAutomatique/) - SAÉ S1.02

Programme autonome qui **rejoue automatiquement une partie** à partir d'un fichier
de déplacements `.dep`.  
Il détecte si la suite constitue une solution valide et peut en éliminer les
séquences inutiles.

**Fonctionnalités principales :**
- Chargement d'un plateau `.sok` et d'une suite de déplacements `.dep`
- Jeu animé avec pause entre chaque coup
- Détection de victoire / échec
- Optimisation de la suite de déplacements (suppression des coups inutiles)
- Sauvegarde de la suite optimisée

---

## 🗂️ Formats de fichiers

| Extension | Contenu |
|-----------|---------|
| `.sok`    | Plateau de jeu (12×12 caractères) |
| `.dep`    | Suite de déplacements enregistrés |

### Caractères d'un fichier `.sok`

| Symbole | Signification |
|---------|---------------|
| `#`     | Mur |
| `$`     | Caisse |
| `.`     | Cible |
| `@`     | Sokoban |
| `*`     | Caisse sur une cible |
| `+`     | Sokoban sur une cible |
| ` `     | Case vide |

### Caractères d'un fichier `.dep`

| Symbole | Signification |
|---------|---------------|
| `g`/`G` | Déplacement à gauche (seul / avec caisse) |
| `h`/`H` | Déplacement vers le haut (seul / avec caisse) |
| `b`/`B` | Déplacement vers le bas (seul / avec caisse) |
| `d`/`D` | Déplacement à droite (seul / avec caisse) |

---

## 🔧 Compilation

Chaque projet se compile indépendamment. Depuis le dossier concerné :

```bash
gcc -Wall -o sokoban main.c
```

> Les bibliothèques `<termios.h>`, `<unistd.h>`, `<fcntl.h>` et `<ctype.h>`
> sont nécessaires selon le projet.

---

## 📐 Conventions de codage

| Règle | Détail |
|-------|--------|
| Nommage des variables | `camelCase` |
| Nommage des constantes | `SNAKE_CASE_MAJUSCULES` |
| Nommage des fonctions | `snake_case` |
| Longueur de ligne | 80 caractères max |
| Longueur de fonction | 60 lignes max |
| Indentations | 5 niveaux max |

---

## 👥 Auteurs

> Projet réalisé à l'**IUT de Lannion** - Département Informatique, Semestre 1.
> Réalisé par Rémi Gabillard