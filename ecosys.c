#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ecosys.h"

float p_ch_dir = 0.01;//0.01
float p_reproduce_proie = 0.4; //0.4
float p_reproduce_predateur = 0.5; 
int temps_repousse_herbe = -15;

//Partie I exercice 4 quastion 2
Animal *creer_animal(int x, int y, float energie) {
  Animal *na = (Animal *)malloc(sizeof(Animal));
  assert(na);
  na->x = x;
  na->y = y;
  na->energie = energie;
  na->dir[0] = rand() % 3 - 1;
  na->dir[1] = rand() % 3 - 1;
  na->suivant = NULL;
  return na;
}

//Partie I exercice 4 quastion 3
Animal *ajouter_en_tete_animal(Animal *liste, Animal *animal) {
  assert(animal);
  assert(!animal->suivant);
  animal->suivant = liste;
  return animal;
}

//Partie I exercice 6 quastion 2
void ajouter_animal(int x, int y,  float energie, Animal **liste_animal){
	assert(0<=x && 0<=y && x<=SIZE_X && y<=SIZE_Y);
	Animal* ani = creer_animal(x, y, energie);
	ani->suivant = *liste_animal;
	*liste_animal = ani;
}

//Partie I exercice 6 quastion 7
void enlever_animal(Animal** liste, Animal* animal){
	assert(liste != NULL);
	assert(*liste != NULL);
	assert(animal != NULL);

	Animal* current_animal = *liste;
	Animal* previous_animal = NULL;

	if(current_animal == animal){
		*liste = current_animal->suivant;
		free(current_animal);
		return;
	}

	while((current_animal != NULL) && (current_animal != animal)){
		previous_animal = current_animal;
		current_animal = current_animal->suivant;
	}
    
	if(current_animal == animal){
		previous_animal->suivant = current_animal->suivant;
		free(current_animal);
	}
	return;
}

//Partie I exercice 6 question 4
Animal* liberer_liste_animaux(Animal *liste){
	Animal* temp = NULL;
	Animal* ani = liste;
	
	while(ani != NULL){
		temp = ani;
		ani = ani->suivant;
		free(temp);
	}
  return NULL;
}

//Partie I exercice 4 quastion 4
unsigned int compte_animal_rec(Animal *la) {
  if (!la) return 0;
  return 1 + compte_animal_rec(la->suivant);
}

//Partie I exercice 4 quastion 4
unsigned int compte_animal_it(Animal *la) {
  int cpt=0;
  while (la) {
    ++cpt;
    la=la->suivant;
  }
  return cpt;
}

//Partie I exercice 5 quastion 1
void afficher_ecosys(Animal *liste_proie, Animal *liste_predateur) {
  unsigned int i, j;
  char ecosys[SIZE_X][SIZE_Y];
  Animal *pa=NULL;

  /* on initialise le tableau */
  for (i = 0; i < SIZE_X; ++i) {
  	assert(0<=i && i<SIZE_X);
    for (j = 0; j < SIZE_Y; ++j) {
    	assert(0<=j && j<SIZE_Y);
      ecosys[i][j]=' ';
    }
  }

  /* on ajoute les proies */
  pa = liste_proie;
  while (pa) {
    ecosys[pa->x][pa->y] = '*';
    pa=pa->suivant;
  }

  /* on ajoute les predateurs */
  pa = liste_predateur;
  while (pa) {
      if ((ecosys[pa->x][pa->y] == '@') || (ecosys[pa->x][pa->y] == '*')) { /* proies aussi present */
        ecosys[pa->x][pa->y] = '@';
      } else {
        ecosys[pa->x][pa->y] = 'O';
      }
    pa = pa->suivant;
  }

  /* on affiche le tableau */
  printf("+");
  for (j = 0; j < SIZE_Y; ++j) {
    assert(0<=j && j<SIZE_Y);
    printf("-");
  }  
  printf("+\n");
  for (i = 0; i < SIZE_X; ++i) {
    assert(0<=i && i<SIZE_X);
    printf("|");
    for (j = 0; j < SIZE_Y; ++j) {
		assert(0<=j && j<SIZE_Y);
      	putchar(ecosys[i][j]);
    }
    printf("|\n");
  }
  printf("+");
  for (j = 0; j<SIZE_Y; ++j) {
  	assert(0<=j && j<SIZE_Y);
    printf("-");
  }
  printf("+\n");
  int nbproie=compte_animal_it(liste_proie);
  int nbpred=compte_animal_it(liste_predateur);
  
  printf("Nb proies : %5d\tNb predateurs : %5d\n", nbproie, nbpred);

}

void clear_screen() {
  printf("\x1b[2J\x1b[1;1H");  /* code ANSI X3.4 pour effacer l'ecran */
}

//Partie II exercice 1 question 1
void ecrire_ecosys(const char *nom_fichier, Animal *liste_predateur, Animal *liste_proie){
	
	FILE* fichier;
	fichier = fopen(nom_fichier, "w"); if(fichier == NULL){printf("Probleme d'ouverture fichier.\n");return;}
	
	fprintf(fichier,"<proies>\n");
	Animal* proie = liste_proie;
	while(proie != NULL){
		fprintf(fichier, "x=%d y=%d dir=[%d %d] e=%f\n", proie->x, proie->y, proie->dir[0], proie->dir[1], proie->energie);
		proie = proie->suivant;
	}
	fprintf(fichier,"</proies>\n");
	
	fprintf(fichier,"<predateurs>\n");
	Animal* predateur = liste_predateur;
	while(predateur != NULL){
		fprintf(fichier, "x=%d y=%d dir=[%d %d] e=%f\n", predateur->x, predateur->y, predateur->dir[0], predateur->dir[1], predateur->energie);
		predateur = predateur->suivant;
	}
	fprintf(fichier,"</predateurs>\n");
	
	fclose(fichier); //<<------
	return;
}

//Partie II exercice 1 question 2
void lire_ecosys(const char *nom_fichier, Animal **liste_predateur, Animal **liste_proie){
	
	assert(*liste_predateur == NULL && *liste_proie == NULL);
	
	FILE* fichier;
	fichier = fopen(nom_fichier, "r"); if(fichier == NULL){printf("Probleme d'ouverture fichier.\n"); return;}
	
	char ligne[256];	
	int x;
	int y;
	int dir[2];
	float e;
	Animal* animal = NULL;
	
	fgets(ligne, 256, fichier);
	assert(strcmp(ligne, "<proies>\n") == 0);
	fgets(ligne, 256, fichier);
	while(strcmp(ligne,"</proies>\n") != 0){
		sscanf(ligne,"x=%d y=%d dir=[%d %d] e=%f", &x, &y, dir+0, dir+1, &e);
		animal = creer_animal(x, y, e);
		animal->dir[0] = *dir;
		animal->dir[1] = *(dir+1);
		*liste_proie = ajouter_en_tete_animal(*liste_proie, animal);
		fgets(ligne, 256, fichier);
	}
	assert(strcmp(ligne, "</proies>\n") == 0);
	
	fgets(ligne, 256, fichier);
	assert(strcmp(ligne, "<predateurs>\n") == 0);
	fgets(ligne, 256, fichier);
	
	while(strcmp(ligne,"</predateurs>\n") != 0){
		sscanf(ligne,"x=%d y=%d dir=[%d %d] e=%f", &x, &y, dir+0, dir+1, &e);
		animal = creer_animal(x, y, e);
		animal->dir[0] = *dir;
		animal->dir[1] = *(dir+1);
		*liste_predateur = ajouter_en_tete_animal(*liste_predateur, animal);
		fgets(ligne, 256, fichier);
	}
	assert(strcmp(ligne,"</predateurs>\n") == 0);

	fclose(fichier);
	return;
}	

int comparer_animaux(Animal* a1, Animal* a2) {
	return (a1->x == a2->x) &&
           (a1->y == a2->y) &&
           (fabs(a1->energie - a2->energie) < 0.01) &&
           (a1->dir[0] == a2->dir[0]) &&
           (a1->dir[1] == a2->dir[1]);
}

//Partie II exercice 2 question 1
void bouger_animaux(Animal *la){
	Animal* ani = la;
	while(ani != NULL){
		assert(0 <= ani->x && ani->x < SIZE_X);
		assert(0 <= ani->y && ani->y < SIZE_Y);
		assert(ani->dir[0] == -1 || ani->dir[0] == 0 || ani->dir[0] == 1);
		assert(ani->dir[1] == -1 || ani->dir[1] == 0 || ani->dir[1] == 1);
        
		if(((float)rand() / RAND_MAX) < p_ch_dir){
			ani->dir[0] = rand() % 3 - 1;
			ani->dir[1] = rand() % 3 - 1;
			assert(ani->dir[0] == -1 || ani->dir[0] == 0 || ani->dir[0] == 1);
			assert(ani->dir[1] == -1 || ani->dir[1] == 0 || ani->dir[1] == 1);
		}
        
		ani->x = (ani->x + ani->dir[0] + SIZE_X) % SIZE_X;
		ani->y = (ani->y + ani->dir[1] + SIZE_Y) % SIZE_Y;
	
		assert(0 <= ani->x && ani->x < SIZE_X);
		assert(0 <= ani->y && ani->y < SIZE_Y);

		ani = ani->suivant;
    }
}

//Partie II exercice 2 question 2
void reproduce(Animal **la){
	Animal* ani = *la;
	while(ani != NULL){
		if(((float)rand()/RAND_MAX)<p_reproduce_proie){
			Animal* new_ani = creer_animal(ani->x, ani->y, ani->energie/2);
			*la = ajouter_en_tete_animal(*la, new_ani);
			ani->energie=ani->energie/2;
		}
		ani = ani->suivant;
	}
}

//Partie II exercice 5 question 1 + Partie II exercice 7 question 3
void rafraichir_proies(Animal **liste_proie, int monde[SIZE_X][SIZE_Y]){
	bouger_animaux(*liste_proie);
	Animal* current_proie = *liste_proie;
	Animal* previous_proie = NULL;
	Animal* temp = NULL;
	
	//Les proies dont l'energie devient inferieure à 0 sont supprimées.
	while(current_proie != NULL){
		current_proie->energie = current_proie->energie - 1;
		if(current_proie->energie <= 0){
			if(previous_proie == NULL){
				temp = current_proie;
				current_proie = current_proie->suivant;
				*liste_proie = current_proie;
				free(temp);
			}
			else{
				previous_proie->suivant = current_proie->suivant;
				free(current_proie);
				current_proie = previous_proie->suivant;
			}
		}
		else{
			previous_proie = current_proie;
			current_proie = current_proie->suivant;
		}
	}
	
	//L'herbe pousse.
	rafraichir_monde(monde);
	
	//Les proies mangent l'herbe
	Animal* proie = *liste_proie;
	while(proie != NULL){
		for(int i=0; i<SIZE_X; i++){
			for(int j=0; j<SIZE_Y; j++){
				if((proie->y == j) && (proie->x == i) && (monde[i][j]>0)){
					proie->energie = proie->energie + monde[i][j];
					monde[i][j] = temps_repousse_herbe;
				}
			}
		}
		proie = proie->suivant;
	}
	//Les proies se reproduisent.	
	reproduce(liste_proie);			
}

//Partie II exercice 6 question 1
Animal* animal_en_XY(Animal* l, int x, int y){
	Animal* animal = l;
	assert(x<SIZE_X && 0<=x);
	assert(y<SIZE_Y && 0<=y);
	while (animal != NULL) {
		if((animal->x == x) && (animal->y == y)){
			return animal;
		}
		animal = animal->suivant;
	}
	return NULL;
}

//Partie II exercice 6 question 2
void rafraichir_predateurs(Animal** liste_predateur, Animal** liste_proie){
	bouger_animaux(*liste_predateur);
	Animal* current_predateur = *liste_predateur;
	Animal* previous_predateur = NULL;
	Animal* temp = NULL;

	while(current_predateur != NULL){
		current_predateur->energie -= 1;
		if(current_predateur->energie <= 0){
			temp = current_predateur;
			if(previous_predateur == NULL) {
				*liste_predateur = current_predateur->suivant;
				current_predateur = *liste_predateur;
			} 
			else{
				previous_predateur->suivant = current_predateur->suivant;
				current_predateur = previous_predateur->suivant;
			}
			free(temp);
        } 
		else{
			previous_predateur = current_predateur;
			current_predateur = current_predateur->suivant;
		}
	}

	Animal* predateur = *liste_predateur;
	while(predateur != NULL){
		Animal* proie = animal_en_XY(*liste_proie, predateur->x, predateur->y);
		while(proie != NULL){
			predateur->energie += proie->energie;
			enlever_animal(liste_proie, proie);
			proie = animal_en_XY(*liste_proie, predateur->x, predateur->y);
		}
		predateur = predateur->suivant;
	}

	reproduce(liste_predateur);
}

//Partie II exercice 7 question 2
void rafraichir_monde(int monde[SIZE_X][SIZE_Y]){
	for(int i=0; i<SIZE_X; i++){
		for(int j=0; j	<SIZE_Y; j++){
			monde[i][j]++;
		}
	}
}
