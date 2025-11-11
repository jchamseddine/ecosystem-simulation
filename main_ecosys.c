//ecosys
#include <assert.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <strings.h>
#include "ecosys.h"

#define NB_PROIES 20
#define NB_PREDATEURS 20
#define T_WAIT 40000


/* Parametres globaux de l'ecosysteme (externes dans le ecosys.h)*/
//Cf ecosys.c


int main(void) {
	srand(time(NULL));
	
	//Partie 2 exercice 4 question 1 
	//Verification de la fonction de déplacement
	//Dans ecosys.c changer la valeur de p_ch_dir à 1
	
	Animal* animal_unique = creer_animal(SIZE_X-1, 5, (float)rand()/RAND_MAX);
	animal_unique->dir[0] = 1;
	animal_unique->dir[1] = -1;
	bouger_animaux(animal_unique);
	if(p_ch_dir == 1){assert(animal_unique->x == 0 && animal_unique->y == 4);}
	liberer_liste_animaux(animal_unique);
	
	//Partie 2 exercice 4 question 2 
	//Verification de la fonction de reproduction
	//Dans ecosys.c changer la valeur de p_reproduce_proie à 1
	
	Animal *proie1 = creer_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0);
	Animal *proie2 = creer_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0);
	Animal *proie3 = creer_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0);
	Animal *proie4 = creer_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0);
	proie1->suivant=proie2;
	proie2->suivant=proie3;
	proie3->suivant=proie4;
	Animal* liste_proies=proie1;
	if(p_reproduce_proie == 1){
		int nbr_mise_a_jour = 5;
		int nbr_proies_initialement = compte_animal_rec(liste_proies);
		for(int i = 1; i<nbr_mise_a_jour+1; i++){
			reproduce(&liste_proies);
			assert(compte_animal_rec(liste_proies) == pow(2,i)*nbr_proies_initialement);
		}
	}
	liberer_liste_animaux(liste_proies);
	
	//Partie II exercice 7 question 1
	//Initialisation du monde
	
	int monde[SIZE_X][SIZE_Y];
	for(int i=0; i<SIZE_X; i++){
		for(int j=0; j<SIZE_Y; j++){
			monde[i][j]=0;
		}
	}
	
	//Partie II exercice 5 question 2
	//Verification de la fonction rafraichir_proies
	
	liste_proies = NULL;

	for(int i=0; i<20; i++){
		ajouter_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0, &liste_proies);
	}
	assert(compte_animal_rec(liste_proies)==20);
	int iterations = 0;
	while(iterations<100 && liste_proies != NULL){
		rafraichir_proies(&liste_proies, monde);
		iterations++;
	}
	liberer_liste_animaux(liste_proies);
	
	//Partie II exercice 6 question 3
	//Verification de la fonction rafraichir_predateurs

	Animal* liste_predateurs = NULL;
	liste_proies = NULL;
	for(int i=0; i<100; i++){
		ajouter_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0, &liste_predateurs);
		ajouter_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0, &liste_proies);
	}
	assert(compte_animal_rec(liste_predateurs)==100);
	assert(compte_animal_rec(liste_proies)==100);
	iterations = 0;
	while(iterations<200 && liste_proies != NULL && liste_predateurs != NULL){
		rafraichir_predateurs(&liste_predateurs, &liste_proies);
		iterations++;
	}
	liberer_liste_animaux(liste_proies);
	liberer_liste_animaux(liste_predateurs);
	
	//Partie II exercice 8
	
	liste_predateurs = NULL; //70 predateurs
	liste_proies = NULL; //100 proies
	iterations = 0;
	for(int i=0; i<70; i++){
		ajouter_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0, &liste_predateurs);
	}
	for(int i=0; i<100; i++){
		ajouter_animal(rand()%(SIZE_X), rand()%(SIZE_Y), ((float)rand()/RAND_MAX)*100.0, &liste_proies);
	}
	int nbr_prois = compte_animal_rec(liste_proies);
	int nbr_predateurs = compte_animal_rec(liste_predateurs);
	//Initialisation du monde
	for(int i=0; i<SIZE_X; i++){
		for(int j=0; j<SIZE_Y; j++){
			monde[i][j]=0;
		}
	}
	//Ecriture dans le fichier 
	FILE* fichier;
	fichier = fopen("Evol_Pop.txt", "w"); if(fichier == NULL){printf("Probleme d'ouverture fichier.\n");return 0;}
	fprintf(fichier,"%d %d %d \n",iterations, compte_animal_rec(liste_proies), compte_animal_rec(liste_predateurs));

	while((iterations<200)&&(liste_proies!=NULL)&&(liste_predateurs!=NULL)){
		rafraichir_proies(&liste_proies, monde);
		rafraichir_predateurs(&liste_predateurs, &liste_proies);
		fprintf(fichier,"%d %d %d \n",iterations, compte_animal_rec(liste_proies), compte_animal_rec(liste_predateurs));
		iterations++;
	}
	fclose(fichier);
	liberer_liste_animaux(liste_proies);
	liberer_liste_animaux(liste_predateurs);
	
	/*
	plot "Evol_Pop.txt" using 1:2 with lines title "proies"
	replot "Evol_Pop.txt" using 1:3 with lines title "prédateurs"
	*/


  return 0;
}

