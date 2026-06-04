/**
  * Fichier : Jeu Sokoban
  * Version : V1
  * Auteur : Rémi GABILLARD - 1B2
  *
  * Date : 09/11/2025
  *
  * Description :
  * Jeu du Sokoban en version non graphique (console).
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
#define MAX_CARACTERE_STR 50
#define NB_VAL_COORDONNEE 2

#define TOUCHE_AVANCER 'z'
#define TOUCHE_RECULER 's'
#define TOUCHE_GAUCHE 'q'
#define TOUCHE_DROITE 'd'
#define TOUCHE_RECOMMENCER 'r'
#define TOUCHE_ABANDON 'x'
#define TOUCHE_BASE '\0'

#define CHAR_MUR '#'
#define CHAR_BOITE '$'
#define CHAR_CIBLE '.'
#define CHAR_SOKOBAN '@'
#define CHAR_BOITE_SUR_CIBLE '*'
#define CHAR_SOKOBAN_SUR_CIBLE '+'
#define CHAR_VIDE ' '

const char CHAR_CONFIRM = 'y';
const char CHAR_CANCEL = 'n';

  // Correspond au nombre de tirets dans
  // l'affichage de l'entête du jeu
const int NB_TIRETS = 47;

  // Constantes représentant l'emplacement d'un
  // coordonnée dans les tableaux
const int X_POS = 0;
const int Y_POS = 1;

// Déclaration des types
typedef char t_plateau[TAILLE][TAILLE];
typedef int t_coordonnee[NB_VAL_COORDONNEE];


// Déclaration des fonctions & procédures
  /** Fonctions données */
int kbhit();
void charger_partie(t_plateau plateau, char fichier[]);
void enregistrer_partie(t_plateau plateau, char fichier[]);

  
  /** Fonctions d'affichage */
void afficher_nom_jeu();
void afficher_entete(int nbDeplacement, char fichier[]);
void afficher_plateau(t_plateau plateau);
int compter_lettres_chaine(char texte[]);

  /** Fonctions d'actions */
void process_touche(
  t_plateau plateau,
  char touche,
  char fileName[],
  int *nbDeplacement,
  bool *abandon
);
void preparer_deplacement(t_plateau plateau, char touche, int *nbDeplacement);
void deplacer(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool peutDeplacerSokoban,
  bool peutDeplacerBoite
);

  /** Fonctions de verifications */
bool gagne(t_plateau plateau);
bool confirmer_action(char typeAction[]);
void get_sokoban_position(t_plateau plateau, t_coordonnee coordonnes);
void get_targets_position(
  char touche,
  t_coordonnee coordSokoban,
  t_coordonnee target1,
  t_coordonnee target2
);
int anti_debordement(int val, int min, int max);

// Programme Principal
int main() {

  // Initialisation des variables
  t_plateau plateau;
  char fileName[MAX_CARACTERE_STR];
  char touche = TOUCHE_BASE;
  int nbDeplacement = 0;
  bool abandon = false;


  // Gère la saisie du nom de la partie à charger
  afficher_nom_jeu();
  printf("Veuillez saisir la partie que vous souhaitez charger : ");
  scanf("%s", fileName);


  // Initialisation de la partie
  nbDeplacement = 0;
  charger_partie(plateau, fileName);

  afficher_entete(nbDeplacement, fileName);
  afficher_plateau(plateau);

  // Boucle principale du jeu
  while (!gagne(plateau) && abandon == false) {
    
    if (kbhit()) {
      touche = getchar();
      process_touche(plateau, touche, fileName, &nbDeplacement, &abandon);

      touche = TOUCHE_BASE;
    }
  }

  // Messages de résultat de la partie
  if (gagne(plateau)) {
    printf("Félicitations ! Vous venez de remporter le niveau :D\n");
  } else {
    printf("Fin du jeu par abandon :(\n");
  }

  return EXIT_SUCCESS;
}

// Fonctions
  /** Fonctions données */
int kbhit() {
	// la fonction retourne :
	// 1 si un caractere est present
	// 0 si pas de caractere présent
	int unCaractere=0;
	struct termios oldt, newt;
	int ch;
	int oldf;

	// mettre le terminal en mode non bloquant
	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
 
	ch = getchar();

	// restaurer le mode du terminal
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	fcntl(STDIN_FILENO, F_SETFL, oldf);
 
	if(ch != EOF){
		ungetc(ch, stdin);
		unCaractere=1;
	} 
	return unCaractere;
}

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

void enregistrer_partie(t_plateau plateau, char fichier[]) {
  FILE * f;
  char finDeLigne='\n';

  f = fopen(fichier, "w");
  for (int ligne=0 ; ligne<TAILLE ; ligne++){
    for (int colonne=0 ; colonne<TAILLE ; colonne++){
      fwrite(&plateau[ligne][colonne], sizeof(char), 1, f);
    }
    fwrite(&finDeLigne, sizeof(char), 1, f);
  }
  fclose(f);
}


  /** Fonctions d'affichage */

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
  printf("\nRappel des touches :");
  printf("\n - %c : Haut | %c : Bas | %c : Gauche | %c : Droite", 
    toupper(TOUCHE_AVANCER),
    toupper(TOUCHE_RECULER),
    toupper(TOUCHE_GAUCHE),
    toupper(TOUCHE_DROITE)
  );
  printf("\n - %c : Abandonner", toupper(TOUCHE_ABANDON));
  printf("\n - %c : Recommencer", toupper(TOUCHE_RECOMMENCER));
  printf("\n");

  if (nbDeplacement > 1) {
    printf("\nVous avez fait : %d déplacements", nbDeplacement);
  } else {
    printf("\nVous avez fait : %d déplacement", nbDeplacement);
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


  /** Fonctions d'action */

// Prépare le déplacement en récupérant les coordonnées
// et en vérifiant si le déplacement pour Sokoban et les caisses.
// Le déplacement est fait dans cette même fonction.
void preparer_deplacement(t_plateau plateau, char touche, int *nbDeplacement) {

  bool peutDeplacerSokoban = false;
  bool peutDeplacerBoite = false;
  
  // Coordonnées de Sokoban
  t_coordonnee coordSokoban;
  get_sokoban_position(plateau, coordSokoban);


  // Coordonnées de l'emplacement visé
  t_coordonnee coordTarget1 = {coordSokoban[X_POS], coordSokoban[Y_POS]};
  t_coordonnee coordTarget2 = {coordSokoban[X_POS], coordSokoban[Y_POS]};
  get_targets_position(touche, coordSokoban, coordTarget1, coordTarget2);

  // Type de caractère au 2ème emplacement après sokoban
  char charTarget2Type = plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]];


  // Adapte en fonction de l'élément directement face à Sokoban (Target1)
  // s'il est possible de faire un déplacement ou non du personnage et de la boite.
  switch (plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]]) {

    case CHAR_VIDE:
    case CHAR_CIBLE: {
      peutDeplacerSokoban = true;
      break;
    }

    case CHAR_BOITE:
    case CHAR_BOITE_SUR_CIBLE: { 
      if (charTarget2Type == CHAR_VIDE || charTarget2Type == CHAR_CIBLE) {
        peutDeplacerBoite = true;
        peutDeplacerSokoban = true;
      }

      break;
    }

    default: {
      peutDeplacerSokoban = false;
    }
  }

  if (peutDeplacerSokoban) {
    *nbDeplacement += 1;
  };

  deplacer(
    plateau,
    coordSokoban,
    coordTarget1,
    coordTarget2,
    peutDeplacerSokoban,
    peutDeplacerBoite
  );
}

// Effectue le déplacement de Sokoban et de la boite dans le plateau de jeu
void deplacer(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool peutDeplacerSokoban,
  bool peutDeplacerBoite
) {

  // Stockage des types d'item aux coordonnées pour
  // les comparer plus facilement
  char charTarget2Type = plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]];
  char charTarget1Type = plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]];
  char charSokobanType = plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]];
  

  // On fait les déplacements un à un, dans l'ordre :
  // Target2, puis Target, puis Sokoban

  // Déplacement de la boite
  if (peutDeplacerBoite) {
    if (charTarget2Type == CHAR_CIBLE) {
      plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]] = CHAR_BOITE_SUR_CIBLE;
    } else {
      plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]] = CHAR_BOITE;
    }

    if (charTarget1Type == CHAR_BOITE_SUR_CIBLE) {
      plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]] = CHAR_CIBLE;
      charTarget1Type = CHAR_CIBLE;
    } else {
      plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]] = CHAR_VIDE;
      charTarget1Type = CHAR_VIDE;
    }
  }

  // Déplacement de sokoban
  if (peutDeplacerSokoban) {
    if (charTarget1Type == CHAR_CIBLE) {
      plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]] = CHAR_SOKOBAN_SUR_CIBLE;
    } else {
      plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]] = CHAR_SOKOBAN;
    }

    if (charSokobanType == CHAR_SOKOBAN_SUR_CIBLE) {
      plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]] = CHAR_CIBLE;
    } else {
      plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]] = CHAR_VIDE;
    }    
  }

}

// Permet d'effectuer l'action correspondante à la touche pressée
void process_touche(
  t_plateau plateau,
  char touche,
  char fileName[],
  int *nbDeplacement,
  bool *abandon
) {
  char nom_fichier[MAX_CARACTERE_STR];

  switch (touche) {
    case TOUCHE_AVANCER:
    case TOUCHE_RECULER:
    case TOUCHE_DROITE:
    case TOUCHE_GAUCHE: {      
      preparer_deplacement(plateau, touche, nbDeplacement);

      afficher_entete(*nbDeplacement, fileName);
      afficher_plateau(plateau);
      break;
    };

    case TOUCHE_ABANDON: {
      if (confirmer_action("abandonner")) {
        *abandon = true;

        if (confirmer_action("sauvegarder")) {
          printf("Veuillez saisir le nom du fichier que vous allez sauvegarder : ");
          scanf("%s.sok", nom_fichier);

          enregistrer_partie(plateau, nom_fichier);
          printf(
            "La partie a été sauvegardée avec succès sous le nom : %s.\n",
            nom_fichier
          );
        }
      } else {
        afficher_entete(*nbDeplacement, fileName);
        afficher_plateau(plateau);
      }
      break;
    }
    
    case TOUCHE_RECOMMENCER: {
      
      if (!confirmer_action("recommencer")) {
        afficher_entete(*nbDeplacement, fileName);
        afficher_plateau(plateau);
      } else {
        *nbDeplacement = 0;
        charger_partie(plateau, fileName);

        afficher_entete(*nbDeplacement, fileName);
        afficher_plateau(plateau);
      }

      break;
    }
  }
}



  /** Fonctions de vérification */
// Vérifie si le joueur a gagné la partie
bool gagne(t_plateau plateau) {
  //Pour savoir si le joueur a gagné, cela revient à vérifier
  //s'il y a une toujours une cible présente sur le plateau
  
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

// Peremt de confirmer une action par l'utilisateur (Oui/Non)
// Via un input de l'utilisateur.
// Renvoie true si l'action est confirmée, false sinon.
// Il est possible de préciser quelle action est confirmée via le paramètre typeAction.
bool confirmer_action(char typeAction[]) {
  bool resultat = false;
  char reponse;

  printf(
    "Souhaitez-vous %s (%c = Oui | %c = non) ? ",
    typeAction, CHAR_CONFIRM, CHAR_CANCEL
  );
  scanf(" %c", &reponse);

  while (reponse != CHAR_CONFIRM && reponse != CHAR_CANCEL) {
    printf("Erreur. Vous n'avez pas confirmé correctement votre action.");
    printf(
      " Souhaitez-vous %s (%c = Oui | %c = non) ? ",
      typeAction, CHAR_CONFIRM, CHAR_CANCEL
    );
    scanf(" %c", &reponse);
  }

  if (reponse == CHAR_CONFIRM) {
    resultat = true;
  }

  return resultat;
}

// Procédure qui donne les coordonnées de Sokoban dans le plateau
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

// Procédure qui donne les coordonnées des 2 emplacements visés
// en fonction de la touche pressée
void get_targets_position(
  char touche,
  t_coordonnee coordSokoban,
  t_coordonnee target1,
  t_coordonnee target2
) {
  // Déplacement des coordonnées pour viser le bon élément
  switch (touche) {
    case TOUCHE_AVANCER: {
      target1[X_POS] -= 1;
      target2[X_POS] -= 2;
      break;
    }
    case TOUCHE_RECULER: {
      target1[X_POS] += 1;
      target2[X_POS] += 2;
      break;
    }
    case TOUCHE_DROITE: {
      target1[Y_POS] += 1;
      target2[Y_POS] += 2;
      break;
    }
    case TOUCHE_GAUCHE: {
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
  if (val < min) return min;
  if (val > max) return max;
  return val;
}