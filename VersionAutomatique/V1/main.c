/**
  * Fichier : Jeu Sokoban - Version automatique
  * Version : V1
  * Auteur : Rémi GABILLARD - 1B2
  *
  * Date : 14/12/2025
  *
  * Description :
  * Jeu du Sokoban en version non graphique (console) avec jeu automatique.
*/

// Importations
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>

// Déclaration des constantes
#define TAILLE 12
#define MAX_DEPLACEMENT_LOG 2000
#define MAX_CARACTERE_STR 50
#define NB_VAL_COORDONNEE 2

#define CHAR_MUR '#'
#define CHAR_BOITE '$'
#define CHAR_CIBLE '.'
#define CHAR_SOKOBAN '@'
#define CHAR_BOITE_SUR_CIBLE '*'
#define CHAR_SOKOBAN_SUR_CIBLE '+'
#define CHAR_VIDE ' '

#define AVANCER 'h'
#define RECULER 'b'
#define GAUCHE 'g'
#define DROITE 'd'

#define AVANCER_B 'H'
#define RECULER_B 'B'
#define GAUCHE_B 'G'
#define DROITE_B 'D'

  // Correspond au nombre de tirets dans
  // l'affichage de l'entête du jeu
const int NB_TIRETS = 47;

  // Constantes représentant l'emplacement d'un
  // coordonnée dans les tableaux
const int X_POS = 0;
const int Y_POS = 1;

  // Nombre de millisecondes de pause entre chaque déplacement
const int NB_MS_WAIT = 250;

// Déclaration des types
typedef char t_plateau[TAILLE][TAILLE];
typedef int t_coordonnee[NB_VAL_COORDONNEE];
typedef char t_tabDeplacement[MAX_DEPLACEMENT_LOG];

// Déclaration des prototypes
void charger_partie(t_plateau plateau, char fichier[]);
void charger_deplacements(t_tabDeplacement t, char fichier[], int * nb);
void afficher_nom_jeu();
void afficher_entete(int nbDeplacement, char fichier[]);
void afficher_plateau(t_plateau plateau);

void initialiser_jeu(
  t_plateau plateau,
  char boardFileName[],
  char moveFileName[],
  t_coordonnee coordSokoban,
  int nbDeplacement,
  int *nbDepTableau,
  t_tabDeplacement deplacements
);
bool process_deplacement(
  t_plateau plateau,
  char deplacement,
  int *nbDeplacement,
  t_coordonnee coordSokoban,
  char partyFileName[]
);

void preparer_deplacement(
  t_plateau plateau,
  char deplacement,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool *doitDeplacerSoko,
  bool *doitDeplacerBoite
);

void exec_deplacer(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool doitDeplacerBoite
);

void get_sokoban_position(t_plateau plateau, t_coordonnee coordonnes);
void get_targets_position(
  char deplacement,
  t_coordonnee coordSokoban,
  t_coordonnee target1,
  t_coordonnee target2
);

int anti_debordement(int val, int min, int max);


bool gagne(t_plateau plateau);
bool check_movement_exist(char deplacement);
bool is_valid_movement(
  char deplacement,
  bool doitDeplacerSoko,
  bool doitDeplacerBoite
);

void ask_text(char prompt[], char input[]);

int main() {
  // Initialisation des variables
  t_plateau plateau;
  t_tabDeplacement deplacements;
  t_coordonnee coordSokoban;
  char partyFileName[MAX_CARACTERE_STR];
  char moveFileName[MAX_CARACTERE_STR];

    
  int nbDeplacement = 0; // Déplacement effectués
  int nbDepTableau = 0; // Déplacements enregistrés

  // Demandes à l'utilisateur
  afficher_nom_jeu();

  ask_text("le plateau", partyFileName);
  ask_text("les déplacements", moveFileName);

  // Initialisation de la partie
  initialiser_jeu(
    plateau, partyFileName, moveFileName, coordSokoban,
    nbDeplacement, &nbDepTableau, deplacements
  );

  for (int i = 0; i < nbDepTableau; i++) {
    bool depEffectue = process_deplacement(
      plateau, deplacements[i], &nbDeplacement,
      coordSokoban, partyFileName
    );

    // Met en pause si le deplacement a été effectué
    // évite de laisser une pause inutile si le
    // déplacement n'a pas été fait
    if (depEffectue) {
      usleep(NB_MS_WAIT * 1000); 
    }
  }

  if (gagne(plateau)) {
    printf("\n\n>> Fin du jeu ! La suite de déplacements \"%s\" ", moveFileName);
    printf("est bien une solution pour la partie \"%s\".\n", partyFileName);
    printf("\nElle contient %d déplacements.\n", nbDeplacement);
  } else {
    printf("\n\n>> Fin du jeu ! La suite de déplacements \"%s\" ", moveFileName);
    printf("N'EST PAS une solution pour la partie \"%s\".\n", partyFileName);
  }

  return EXIT_SUCCESS;
}


/*
    *
    * Fonctions données
    *
*/
void charger_partie(t_plateau plateau, char fichier[]) {
    FILE * f;
    char finDeLigne;

    f = fopen(fichier, "r");
    if (f==NULL){
        printf("ERREUR SUR FICHIER");
        exit(EXIT_FAILURE);
    } else {
        for (int ligne=0 ; ligne<TAILLE ; ligne++){
            for (int colonne=0 ; colonne<TAILLE ; colonne++){
                fread(&plateau[ligne][colonne], sizeof(char), 1, f);
            }
            fread(&finDeLigne, sizeof(char), 1, f);
        }
        fclose(f);
    }
}

void charger_deplacements(t_tabDeplacement t, char fichier[], int * nb) {
    FILE * f;
    char dep;
    *nb = 0;

    f = fopen(fichier, "r");
    if (f==NULL){
        printf("FICHIER NON TROUVE\n");
    } else {
        fread(&dep, sizeof(char), 1, f);
        if (feof(f)){
            printf("FICHIER VIDE\n");
        } else {
            while (!feof(f)){
                t[*nb] = dep;
                (*nb)++;
                fread(&dep, sizeof(char), 1, f);
            }
        }
    }
    fclose(f);
}




/*
    *
    * Fonctions d'affichage
    *
*/

// Retourne le nombre (un entier) de lettres dans une
// chaîne de caractères (sans compter le caractère de fin)
int compter_lettres_chaine(char texte[]) {
  int i = 0;
  
  while (texte[i] != '\0') {
    i++;
  }

  return i;
}

// Affiche le nom du jeu en ASCII et supprime le contenu de la console
void afficher_nom_jeu() {
  system("clear");

  printf(" ____        _         _                 \n");
  printf("/ ___|  ___ | | _____ | |__   __ _ _ __  \n");
  printf("\\___ \\ / _ \\| |/ / _ \\| '_ \\ / _` | '_ \\ \n");
  printf(" ___) | (_) |   < (_) | |_) | (_| | | | |\n");
  printf("|____/ \\___/|_|\\_\\___/|_.__/ \\__,_|_| |_|\n");
  printf("\n");
}

void afficher_entete(int nbDeplacement, char fichier[]) {
  // L'entête du jeu contient toujours le nom du jeu
  afficher_nom_jeu();

  printf("\nBienvenue sur votre partie de Sokoban.");
  printf("\n");

  if (nbDeplacement > 1) {
    printf("\nIl y a eu : %d déplacements", nbDeplacement);
  } else {
    printf("\nIl y a eu : %d déplacement", nbDeplacement);
  }

  printf("\n\n");
  for (int i = 0; i < NB_TIRETS; i++) {
    printf("-");
  }
  
  // Affiche le nom du fichier place à droite par
  // rapport à la fin des tirets
  printf("\n");
  for (int i = 0; i < (NB_TIRETS - compter_lettres_chaine(fichier)); i++) {
    printf(" ");
  }
  printf("%s", fichier);

  printf("\n\n");
}

void afficher_plateau(t_plateau plateau) {
  char printChar;

  for (int i = 0; i < TAILLE; i++) {
    for (int j = 0; j < TAILLE; j++) {
      printChar = plateau[i][j];
      
      // Changement des caractères à ne pas afficher
      if (printChar == CHAR_BOITE_SUR_CIBLE) {
        printChar = CHAR_BOITE;
      } else if (printChar == CHAR_SOKOBAN_SUR_CIBLE) {
        printChar = CHAR_SOKOBAN;
      }

      printf("%c", printChar);
    }

    printf("\n");
  }
}




/*
    *
    * Fonctions d'action
    *
*/

void initialiser_jeu(
  t_plateau plateau,
  char boardFileName[],
  char moveFileName[],
  t_coordonnee coordSokoban,
  int nbDeplacement,
  int *nbDepTableau,
  t_tabDeplacement deplacements
) {
  charger_partie(plateau, boardFileName);
  charger_deplacements(deplacements, moveFileName, nbDepTableau);

  afficher_entete(nbDeplacement, boardFileName);
  afficher_plateau(plateau);

  get_sokoban_position(plateau, coordSokoban);
}

bool process_deplacement(
  t_plateau plateau,
  char deplacement,
  int *nbDeplacement,
  t_coordonnee coordSokoban,
  char partyFileName[]
) {
  bool deplacementEffectue = false;

  if (check_movement_exist(deplacement)) {
    t_coordonnee coordTarget1 = {coordSokoban[X_POS], coordSokoban[Y_POS]};
    t_coordonnee coordTarget2 = {coordSokoban[X_POS], coordSokoban[Y_POS]};

    bool doitDeplacerBoite;
    bool doitDeplacerSoko;

    preparer_deplacement(
      plateau, tolower(deplacement), coordSokoban,
      coordTarget1, coordTarget2, &doitDeplacerSoko, &doitDeplacerBoite
    );
    
    if (is_valid_movement(deplacement, doitDeplacerSoko, doitDeplacerBoite)) {
      exec_deplacer(
        plateau, coordSokoban,
        coordTarget1, coordTarget2,
        doitDeplacerBoite
      );

      (*nbDeplacement)++;

      afficher_entete(*nbDeplacement, partyFileName);
      afficher_plateau(plateau);

      deplacementEffectue = true;
    }
  }

  return deplacementEffectue;
}

void preparer_deplacement(
  t_plateau plateau,
  char deplacement,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool *doitDeplacerSoko,
  bool *doitDeplacerBoite
) {

  *doitDeplacerSoko = false;
  *doitDeplacerBoite = false;


  // Coordonnées de l'emplacement visé
  get_targets_position(deplacement, coordSokoban, coordTarget1, coordTarget2);

  // Type de caractère au 2ème emplacement après sokoban
  char charTarget2Type = plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]];


  // Adapte en fonction de l'élément directement face à Sokoban (Target1)
  // s'il est possible de faire un déplacement ou non du personnage et de la boite.
  switch (plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]]) {

    case CHAR_VIDE:
    case CHAR_CIBLE: {
      *doitDeplacerSoko = true;
      break;
    }

    case CHAR_BOITE:
    case CHAR_BOITE_SUR_CIBLE: { 
      if (charTarget2Type == CHAR_VIDE || charTarget2Type == CHAR_CIBLE) {
        *doitDeplacerBoite = true;
        *doitDeplacerSoko = true;
      }

      break;
    }

    default: {
      *doitDeplacerSoko = false;
    }
  }

}

void exec_deplacer(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool doitDeplacerBoite
) {

  char charSokoban = plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]];
  char charTarget1 = plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]];
  char charTarget2 = plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]];

  // Déplacement de la boite si nécessaire
  if (doitDeplacerBoite) {
    plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]] = 
      charTarget2 == CHAR_CIBLE ? CHAR_BOITE_SUR_CIBLE: CHAR_BOITE;

    plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]] =
      charTarget1 == CHAR_BOITE_SUR_CIBLE ? CHAR_CIBLE: CHAR_VIDE;

    charTarget1 = plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]];
  }

  // Déplacement du Sokoban
  plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]] = 
    charTarget1 == CHAR_CIBLE ? CHAR_SOKOBAN_SUR_CIBLE: CHAR_SOKOBAN;

  plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]] =
    charSokoban == CHAR_SOKOBAN_SUR_CIBLE ? CHAR_CIBLE: CHAR_VIDE;

  coordSokoban[X_POS] = coordTarget1[X_POS];
  coordSokoban[Y_POS] = coordTarget1[Y_POS];
}

void get_sokoban_position(t_plateau plateau, t_coordonnee coordonnes) {

  bool trouve = false;
  int ligne = 0;

  while (!trouve && ligne < TAILLE) {
    int colonne = 0;

    while (!trouve && colonne < TAILLE) {
      if (
        plateau[ligne][colonne] == CHAR_SOKOBAN ||
        plateau[ligne][colonne] == CHAR_SOKOBAN_SUR_CIBLE
      ) {

        trouve = true;
      }
      
      coordonnes[Y_POS] = colonne;
      colonne++;
    }

    coordonnes[X_POS] = ligne;
    ligne++;
  }
}

// Procédure qui donne les coordonnées des 2 emplacements
// visés en fonction de la touche pressée
void get_targets_position(
  char touche,
  t_coordonnee coordSokoban,
  t_coordonnee target1,
  t_coordonnee target2
) {
  // Déplacement des coordonnées pour viser le bon élément
  switch (touche) {
    case AVANCER: {
      target1[X_POS] -= 1;
      target2[X_POS] -= 2;
      break;
    }
    case RECULER: {
      target1[X_POS] += 1;
      target2[X_POS] += 2;
      break;
    }
    case DROITE: {
      target1[Y_POS] += 1;
      target2[Y_POS] += 2;
      break;
    }
    case GAUCHE: {
      target1[Y_POS] -= 1;
      target2[Y_POS] -= 2;
      break;
    }
  }


  // Replaçage des coordonnées en cas d'index erroné
  // S'il y a débordement, il y a toujours un mur sur les bords
  // qui va empêcher le déplacement
  target1[X_POS] = anti_debordement(target1[X_POS], 0, TAILLE - 1);
  target1[Y_POS] = anti_debordement(target1[Y_POS], 0, TAILLE - 1);

  target2[X_POS] = anti_debordement(target2[X_POS], 0, TAILLE - 1);
  target2[Y_POS] = anti_debordement(target2[Y_POS], 0, TAILLE - 1);
}



// Permet d'empêcher les débordements d'index
// en renvoyant la valeur min ou max si la valeur
// dépasse les bornes.
int anti_debordement(int val, int min, int max) {
  if (val < min) {
    val = min;
  }

  if (val > max) {
    val = max;
  }

  return val;
}



/*
  *
  * Fonctions de vérification
  *
*/

bool gagne(t_plateau plateau) {
  // Pour savoir si le joueur a gagné, cela revient à vérifier
  // s'il y a une toujours une cible présente sur le plateau
  
  bool trouve = false;
  int ligne = 0;

  while (!trouve && ligne < TAILLE) {
    int colonne = 0;

    while (!trouve && colonne < TAILLE) {
      if (
        plateau[ligne][colonne] == CHAR_CIBLE ||
        plateau[ligne][colonne] == CHAR_SOKOBAN_SUR_CIBLE
      ) {
        trouve = true;
      }

      colonne++;
    }

    ligne++;
  }


  // On renvoie l'inverse de trouve car si une cible
  // est trouvée, alors on a perdu à l'inverse, si
  // on ne trouve pas de cible, on a gagné.
  return !trouve;
}

bool check_movement_exist(char deplacement) {
  return deplacement == AVANCER || deplacement == RECULER ||
         deplacement == GAUCHE || deplacement == DROITE ||
         deplacement == AVANCER_B || deplacement == RECULER_B ||
         deplacement == GAUCHE_B || deplacement == DROITE_B;
}

bool is_valid_movement(
  char deplacement,
  bool doitDeplacerSoko,
  bool doitDeplacerBoite
) {
  bool valAReturn = false;

  if (
    !doitDeplacerSoko ||
    (
      (
        deplacement == AVANCER || deplacement == RECULER ||
        deplacement == GAUCHE || deplacement == DROITE
      )
      &&
      doitDeplacerBoite
    ) || (
      (
        deplacement == AVANCER_B || deplacement == RECULER_B ||
        deplacement == GAUCHE_B || deplacement == DROITE_B
      )
      &&
      !doitDeplacerBoite
    )
  ) {
    valAReturn = false;
  } else {
    valAReturn = true;
  }

  return valAReturn;
}

void ask_text(char prompt[], char input[]) {
  printf("Veuillez saisir %s que vous souhaitez charger : ", prompt);
  scanf("%s", input);
}