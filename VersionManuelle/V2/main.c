/**
  * Fichier : Jeu Sokoban
  * Version : V2
  * Auteur : Rémi GABILLARD - 1B2
  *
  * Date : 30/11/2025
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
#define MAX_DEPLACEMENT_LOG 2000
#define MAX_CARACTERE_STR 50
#define NB_VAL_COORDONNEE 2

#define TOUCHE_AVANCER 'z'
#define TOUCHE_RECULER 's'
#define TOUCHE_GAUCHE 'q'
#define TOUCHE_DROITE 'd'
#define TOUCHE_RECOMMENCER 'r'
#define TOUCHE_ABANDON 'x'
#define TOUCHE_BASE '\0'
#define TOUCHE_AUGMENTER_ZOOM '+'
#define TOUCHE_DIMINUER_ZOOM '-'
#define TOUCHE_UNDO 'u'

#define CHAR_MUR '#'
#define CHAR_BOITE '$'
#define CHAR_CIBLE '.'
#define CHAR_SOKOBAN '@'
#define CHAR_BOITE_SUR_CIBLE '*'
#define CHAR_SOKOBAN_SUR_CIBLE '+'
#define CHAR_VIDE ' '

#define LOG_AVANCER 'h'
#define LOG_RECULER 'b'
#define LOG_GAUCHE 'g'
#define LOG_DROITE 'd'

#define LOG_AVANCER_B 'H'
#define LOG_RECULER_B 'B'
#define LOG_GAUCHE_B 'G'
#define LOG_DROITE_B 'D'

const char CHAR_CONFIRM = 'y';
const char CHAR_CANCEL = 'n';

  // Correspond au nombre de tirets dans
  // l'affichage de l'entête du jeu
const int NB_TIRETS = 47;

  // Constantes représentant l'emplacement d'un
  // coordonnée dans les tableaux
const int X_POS = 0;
const int Y_POS = 1;

const int DEFAULT_ZOOM_LEVEL = 1;
const int MIN_ZOOM_LEVEL = 1;
const int MAX_ZOOM_LEVEL = 3;

// Déclaration des types
typedef char t_plateau[TAILLE][TAILLE];
typedef int t_coordonnee[NB_VAL_COORDONNEE];
typedef char t_tabDeplacement[MAX_DEPLACEMENT_LOG];


// Déclaration des fonctions & procédures
  /** Fonctions données */
int kbhit();
void charger_partie(t_plateau plateau, char fichier[]);
void enregistrer_partie(t_plateau plateau, char fichier[]);
void enregistrer_deplacements(t_tabDeplacement t, int nb, char fic[]);
  
  /** Fonctions d'affichage */
void afficher_nom_jeu();
void afficher_entete(int nbDeplacement, char fichier[]);
void afficher_plateau(t_plateau plateau, int zoomLevel);
int compter_lettres_chaine(char texte[]);

  /** Fonctions d'actions */
void process_touche(
  t_plateau plateau,
  char touche,
  char fileName[],
  int *nbDeplacement,
  bool *abandon,
  int *zoomLevel,
  t_tabDeplacement deplacements,
  t_coordonnee coordSokoban
);
void preparer_deplacement(
  t_plateau plateau,
  char touche,
  int *nbDeplacement,
  t_tabDeplacement deplacements,
  t_coordonnee coordSokoban
);
void exec_deplacer(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool peutDeplacerBoite,
  bool estAnnulation
);
void deplacer_sokoban(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  char charSokoban,
  char charTarget1
);
void deplacer_boite(
  t_plateau plateau,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  char charTarget1,
  char charTarget2
);
void ajouter_deplacement(
  t_tabDeplacement deplacements,
  int nbDeplacement,
  char touche,
  bool boiteDeplacee
);
void annuler_dernier_deplacement(
  t_plateau plateau,
  t_tabDeplacement deplacements,
  int *nbDeplacement,
  t_coordonnee coordSokoban
);
void process_enregistrer_deplacement(
  t_tabDeplacement deplacements,
  int nbDeplacement
);
void update_zoom_level(
  t_plateau plateau,
  char fileName[],
  int *nbDeplacement,
  int *zoomLevel,
  int amount
);
void process_recommencer(
  t_plateau plateau,
  char fileName[],
  int *nbDeplacement,
  t_coordonnee coordSokoban,
  int *zoomLevel
);
void process_abandon(
  t_plateau plateau,
  char fileName[],
  int *nbDeplacement,
  bool *abandon,
  int *zoomLevel,
  char nom_fichier[]
);
void initialiser_partie(
  t_plateau plateau,
  char fileName[],
  t_coordonnee coordSokoban,
  int *nbDeplacement,
  int zoomLevel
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
void get_targets_cancel_position(
  char touche,
  t_coordonnee coordSokoban,
  t_coordonnee devant,
  t_coordonnee derriere
);
int anti_debordement(int val, int min, int max);
bool est_annulation_boite(char touche);

// Programme Principal
int main() {

  // Initialisation des variables
  t_plateau plateau;
  t_tabDeplacement deplacements;
  t_coordonnee coordSokoban;
  char fileName[MAX_CARACTERE_STR];
  char touche = TOUCHE_BASE;
  int nbDeplacement = 0;
  bool abandon = false;
  int zoomLevel = DEFAULT_ZOOM_LEVEL;

  // Gère la saisie du nom de la partie à charger
  afficher_nom_jeu();
  printf("Veuillez saisir la partie que vous souhaitez charger : ");
  scanf("%s", fileName);


  // Initialisation de la partie
  initialiser_partie(
    plateau, fileName, coordSokoban, &nbDeplacement, zoomLevel
  );

  // Boucle principale du jeu
  while (!gagne(plateau) && abandon == false) {
    
    if (kbhit()) {
      touche = getchar();
      process_touche(
        plateau, touche, fileName, &nbDeplacement,
        &abandon, &zoomLevel, deplacements, coordSokoban
      );

      touche = TOUCHE_BASE;
    }
  }

  process_enregistrer_deplacement(deplacements, nbDeplacement);

  // Messages de résultat de la partie
  printf("\n\n>> Fin du jeu !");
  if (gagne(plateau)) {
    printf(" Félicitations, Vous venez de remporter le niveau :D\n");
  } else {
    printf(" Vous avez abandonné la partie :(\n");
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

void enregistrer_deplacements(t_tabDeplacement t, int nb, char fic[]) {
    FILE * f;

    f = fopen(fic, "w");
    fwrite(t,sizeof(char), nb, f);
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
  printf("\n - %c : Annuler", toupper(TOUCHE_UNDO));
  printf("\n - %c/%c : Augmenter/Réduire le zoom",
    toupper(TOUCHE_AUGMENTER_ZOOM), toupper(TOUCHE_DIMINUER_ZOOM)
  );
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

void afficher_plateau(t_plateau plateau, int zoomLevel) {
  char printChar;

  for (int i = 0; i < TAILLE * zoomLevel; i++) {
    for (int j = 0; j < TAILLE * zoomLevel; j++) {
      printChar = plateau[i/zoomLevel][j/zoomLevel];
      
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
void initialiser_partie(
  t_plateau plateau,
  char fileName[],
  t_coordonnee coordSokoban,
  int *nbDeplacement,
  int zoomLevel
) {
  *nbDeplacement = 0;
  charger_partie(plateau, fileName);

  afficher_entete(*nbDeplacement, fileName);
  afficher_plateau(plateau, zoomLevel);

  get_sokoban_position(plateau, coordSokoban);
}


// Prépare le déplacement en récupérant les coordonnées
// et en vérifiant si le déplacement pour Sokoban et les caisses.
// Le déplacement est fait dans cette même fonction.
void preparer_deplacement(
  t_plateau plateau,
  char touche,
  int *nbDeplacement,
  t_tabDeplacement deplacements,
  t_coordonnee coordSokoban
) {

  bool peutDeplacerSokoban = false;
  bool peutDeplacerBoite = false;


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
    exec_deplacer(plateau, coordSokoban, coordTarget1, coordTarget2,
      peutDeplacerBoite, false);

    ajouter_deplacement(deplacements, *nbDeplacement, touche,
      peutDeplacerBoite);

    *nbDeplacement += 1;
  };

}

// Effectue le déplacement de Sokoban et de la boite dans le plateau de jeu
void exec_deplacer(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget1,
  t_coordonnee coordTarget2,
  bool peutDeplacerBoite,
  bool estAnnulation
) {

  if (!estAnnulation) {
    // On décale la boite en premier lieu, puis sokoban
    if (peutDeplacerBoite) {
      deplacer_boite(plateau, coordTarget1, coordTarget2,
        plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]],
        plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]]
      );
    }

    deplacer_sokoban(plateau, coordSokoban, coordTarget1,
      plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]],
      plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]]
    );
  } else {
    // On remet d'abord sokoban à son ancien emplacement puis 
    // ont décale les boites si nécessaire
    //
    // -> Inverse de ce qui est fait en déplacement normal
    deplacer_sokoban(plateau, coordSokoban, coordTarget1,
      plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]],
      plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]]
    );
    
    if (peutDeplacerBoite) {
      deplacer_boite(plateau, coordTarget2, coordSokoban,
        plateau[coordTarget1[X_POS]][coordTarget1[Y_POS]],
        plateau[coordTarget2[X_POS]][coordTarget2[Y_POS]]
      );
    }
  }

  coordSokoban[X_POS] = coordTarget1[X_POS];
  coordSokoban[Y_POS] = coordTarget1[Y_POS];
}

// Déplace Sokoban de son emplacement vers celui indiqué.
void deplacer_sokoban(
  t_plateau plateau,
  t_coordonnee coordSokoban,
  t_coordonnee coordTarget,
  char charSokoban,
  char charTarget1
) {

  plateau[coordTarget[X_POS]][coordTarget[Y_POS]] = 
    charTarget1 == CHAR_CIBLE ? CHAR_SOKOBAN_SUR_CIBLE: CHAR_SOKOBAN;

  plateau[coordSokoban[X_POS]][coordSokoban[Y_POS]] =
    charSokoban == CHAR_SOKOBAN_SUR_CIBLE ? CHAR_CIBLE: CHAR_VIDE;

}

// Déplace la boite de son emplacement vers celui indiqué.
void deplacer_boite(
  t_plateau plateau,
  t_coordonnee coordBoite,
  t_coordonnee coordTarget,
  char charTarget1,
  char charTarget2
) {
  plateau[coordTarget[X_POS]][coordTarget[Y_POS]] = 
    charTarget2 == CHAR_CIBLE ? CHAR_BOITE_SUR_CIBLE: CHAR_BOITE;

  plateau[coordBoite[X_POS]][coordBoite[Y_POS]] =
    charTarget1 == CHAR_BOITE_SUR_CIBLE ? CHAR_CIBLE: CHAR_VIDE;
}

// Ajoute dans le tableau de déplacements le déplacement effectué
void ajouter_deplacement(
  t_tabDeplacement deplacements,
  int nbDepla,
  char touche,
  bool boiteDeplacee
) {
  // Protection contre le dépassement du tableau
  // (pour les joueurs très très mauvais)
  if (nbDepla < MAX_DEPLACEMENT_LOG) {
    switch (touche) {
      case TOUCHE_AVANCER: {
        deplacements[nbDepla] = boiteDeplacee ? LOG_AVANCER_B: LOG_AVANCER;
        break;
      }
      case TOUCHE_RECULER: {
        deplacements[nbDepla] = boiteDeplacee ? LOG_RECULER_B: LOG_RECULER;
        break;
      }
      case TOUCHE_GAUCHE: {
        deplacements[nbDepla] = boiteDeplacee ? LOG_GAUCHE_B: LOG_GAUCHE;
        break;
      }
      case TOUCHE_DROITE: {
        deplacements[nbDepla] = boiteDeplacee ? LOG_DROITE_B: LOG_DROITE;
        break;
      }
    }
  }
}

// Permet d'effectuer l'action correspondante à la touche pressée
void process_touche(
  t_plateau plateau,char touche,char fileName[],int *nbDeplacement,
  bool *abandon, int *zoomLevel, t_tabDeplacement deplacements,
  t_coordonnee coordSokoban
) {
  char nom_fichier[MAX_CARACTERE_STR];

  switch (touche) {
    case TOUCHE_AVANCER:
    case TOUCHE_RECULER:
    case TOUCHE_DROITE:
    case TOUCHE_GAUCHE: {      
      preparer_deplacement(
        plateau, touche, nbDeplacement, deplacements, coordSokoban
      );

      afficher_entete(*nbDeplacement, fileName);
      afficher_plateau(plateau, *zoomLevel);
      break;
    };

    case TOUCHE_ABANDON: {
      process_abandon(
        plateau, fileName, nbDeplacement, abandon, zoomLevel, nom_fichier
      );

      break;
    }
    
    case TOUCHE_RECOMMENCER: {
      process_recommencer(
        plateau, fileName, nbDeplacement, coordSokoban, zoomLevel
      );
      break;
    }

    case TOUCHE_AUGMENTER_ZOOM: {
      update_zoom_level(plateau, fileName, nbDeplacement, zoomLevel, 1);
      break;
    }

    case TOUCHE_DIMINUER_ZOOM: {
      update_zoom_level(plateau, fileName, nbDeplacement, zoomLevel, -1);
      break;
    }

    case TOUCHE_UNDO: {
      annuler_dernier_deplacement(
        plateau, deplacements, nbDeplacement, coordSokoban
      );

      afficher_entete(*nbDeplacement, fileName);
      afficher_plateau(plateau, *zoomLevel);
      break;
    }
  }
}

// Annule le dernier déplacement enregistré dans le tableau 
// des déplacements et met à jour le plateau de jeu ainsi
// que le nombre de déplacements en conséquence
void annuler_dernier_deplacement(
  t_plateau plateau,
  t_tabDeplacement deplacements,
  int *nbDeplacement,
  t_coordonnee coordSokoban
) {

  char deplacementType = deplacements[(*nbDeplacement)-1];

  if (*nbDeplacement > 0) {

    // Coordonnées de l'emplacement visé
    t_coordonnee coordDevant = {coordSokoban[X_POS], coordSokoban[Y_POS]};
    t_coordonnee coordDerriere = {coordSokoban[X_POS], coordSokoban[Y_POS]};
    get_targets_cancel_position(
      tolower(deplacementType),
      coordSokoban,
      coordDevant,
      coordDerriere
    );

    exec_deplacer(
      plateau,
      coordSokoban,
      coordDerriere,
      coordDevant,
      est_annulation_boite(deplacementType),
      true
    );
    
    *nbDeplacement = (*nbDeplacement) - 1;
  }
}

// Propose à l'utilisateur d'enregistrer les déplacements effectués
// et gère l'enregistrement si l'utilisateur confirme l'action
void process_enregistrer_deplacement(
  t_tabDeplacement deplacements,
  int nbDeplacement
) {
  char nom_fichier[MAX_CARACTERE_STR];

  if (confirmer_action("enregistrer les déplacements effectués")) {
    printf(
      "Veuillez saisir le nom du fichier pour enregistrer les déplacements : "
    );
    scanf("%s.dep", nom_fichier);

    enregistrer_deplacements(deplacements, nbDeplacement, nom_fichier);

    printf(
      ">> Les déplacements ont été enregistrés sous le nom : %s\n",
      nom_fichier
    );
  } else {
    printf(">> Les déplacements n'ont pas été enregistrés.\n");
  }
}

// Augmente ou diminue le niveau de zoom en fonction de la valeur donnée,
// empêche de mettre un niveau trop petit ou trop grand, puis
// met à jour l'affichage du plateau.
void update_zoom_level(
  t_plateau plateau,
  char fileName[],
  int *nbDeplacement,
  int *zoomLevel,
  int amount
) {
  *zoomLevel += amount;
  *zoomLevel = anti_debordement(*zoomLevel, MIN_ZOOM_LEVEL, MAX_ZOOM_LEVEL);

  afficher_entete(*nbDeplacement, fileName);
  afficher_plateau(plateau, *zoomLevel);
}

// Demande à l'utilisateur s'il souhaite abandonner la partie,
// et propose la sauvegarde si l'utilisateur confirme l'abandon.
void process_abandon(
  t_plateau plateau,
  char fileName[],
  int *nbDeplacement,
  bool *abandon,
  int *zoomLevel,
  char nom_fichier[]
) {
  if (confirmer_action("abandonner")) {
    *abandon = true;
 
    if (confirmer_action("sauvegarder le plateau")) {
      printf(
        "Veuillez saisir le nom du fichier que vous allez sauvegarder : "
      );
      scanf("%s.sok", nom_fichier);

      enregistrer_partie(plateau, nom_fichier);
      printf(
        ">> Le plateau a été sauvegardé avec succès sous le nom : %s.\n",
        nom_fichier
      );
    } else {
      printf(">> Le plateau n'a pas été sauvegardé.\n");
    }
  } else {
    afficher_entete(*nbDeplacement, fileName);
    afficher_plateau(plateau, *zoomLevel);
  }
}

// Demande à l'utilisateur s'il souhaite recommencer la partie,
// et réinitialise la partie si l'utilisateur confirme l'action.
void process_recommencer(
  t_plateau plateau,
  char fileName[],
  int *nbDeplacement,
  t_coordonnee coordSokoban,
  int *zoomLevel
) {
  if (confirmer_action("recommencer")) {
    // Recommencer la partie revient à la réinitialiser
    initialiser_partie(
      plateau, fileName, coordSokoban, nbDeplacement, *zoomLevel
    );
  } else {
    afficher_entete(*nbDeplacement, fileName);
    afficher_plateau(plateau, *zoomLevel);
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

// Permet de confirmer une action par l'utilisateur (Oui/Non)
// Via un input de l'utilisateur.
// Renvoie true si l'action est confirmée, false sinon.
// Il est possible de préciser quelle action est confirmée
// via le paramètre typeAction.
bool confirmer_action(char typeAction[]) {
  bool resultat = false;
  char reponse;

  printf(
    "\nSouhaitez-vous %s (%c = Oui | %c = non) ? ",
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

// Procédure qui donne les coordonnées des 2 emplacements adjacents
// à Sokoban en fonction du caractère enregistré à annuler
void get_targets_cancel_position(
  char logChar,
  t_coordonnee coordSokoban,
  t_coordonnee devant,
  t_coordonnee derriere
) {
  // Déplacement des coordonnées pour viser le bon élément
  switch (logChar) {
    case LOG_AVANCER:
    case LOG_AVANCER_B: {
      devant[X_POS] -= 1;
      derriere[X_POS] += 1;
      break;
    }
    case LOG_RECULER:
    case LOG_RECULER_B: {
      devant[X_POS] += 1;
      derriere[X_POS] -= 1;
      break;
    }
    case LOG_DROITE:
    case LOG_DROITE_B: {
      devant[Y_POS] += 1;
      derriere[Y_POS] -= 1;
      break;
    }
    case LOG_GAUCHE:
    case LOG_GAUCHE_B: {
      devant[Y_POS] -= 1;
      derriere[Y_POS] += 1;
      break;
    }
  }

  // Pas d'anti-débordement car s'il était présent avant, c'est
  // qu'il pouvait y aller sans problème.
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

// Renvoie true si le caractère correspond à une annulation
// de déplacement avec une boite, false sinon.
bool est_annulation_boite(char logChar) {
  bool result = false;

  if (
    logChar == LOG_AVANCER_B ||
    logChar == LOG_DROITE_B ||
    logChar == LOG_GAUCHE_B ||
    logChar == LOG_RECULER_B
  ) {
    result = true;
  }

  return result;
}