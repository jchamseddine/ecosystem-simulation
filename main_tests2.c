//tests_ecosys2
#include <assert.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "ecosys.h"


int main(void){
	srand(time(NULL));
	
	//Partie I exercice 6 quastion 2
	Animal* liste_proies = NULL;
	Animal* liste_predateurs = NULL;
	Animal* animal = NULL;
	
	//Creation d'un liste de 20 proies et d'un liste de 20 predateurs
	
	for(int i=0; i<20; i++){
		ajouter_animal(rand()%SIZE_X, rand()%SIZE_Y, ((float)rand()/RAND_MAX)*100.0, &liste_proies);
		ajouter_animal(rand()%SIZE_X, rand()%SIZE_Y, ((float)rand()/RAND_MAX)*100.0, &liste_predateurs);
	}
	assert(compte_animal_rec(liste_predateurs) == compte_animal_rec(liste_proies) && compte_animal_rec(liste_proies) == 20);
	//Affichage de l'écosystème
	afficher_ecosys(liste_predateurs, liste_proies);
	

	
	//Suppression de quelques proies et predateurs
	
	//Pour les proies
	Animal* animal_proie1 = liste_proies->suivant->suivant->suivant;
	Animal* animal_proie2 = liste_proies->suivant->suivant->suivant->suivant->suivant->suivant;
	Animal* animal_proie3 = liste_proies->suivant->suivant->suivant->suivant->suivant->suivant->suivant;
	
	enlever_animal(&liste_proies, animal_proie1);
	enlever_animal(&liste_proies, animal_proie2);
	enlever_animal(&liste_proies, animal_proie3);
	
	assert(compte_animal_rec(liste_proies) == 17);
	
	animal = liste_proies;
	while(animal != NULL){
		assert(animal != animal_proie1 && animal != animal_proie2 && animal != animal_proie3);
		animal = animal->suivant;
	}
	
	//Pour les predateurs
	Animal* animal_predateur1 = liste_predateurs->suivant->suivant->suivant;
	Animal* animal_predateur2 = liste_predateurs->suivant->suivant->suivant->suivant->suivant->suivant;
	Animal* animal_predateur3 = liste_predateurs->suivant->suivant->suivant->suivant->suivant->suivant->suivant;

	enlever_animal(&liste_predateurs, animal_predateur1);
	enlever_animal(&liste_predateurs, animal_predateur2);
	enlever_animal(&liste_predateurs, animal_predateur3);
	
	assert(compte_animal_rec(liste_proies) == 17);
	assert(compte_animal_rec(liste_predateurs) == 17);
	
	animal = liste_predateurs;
	while(animal != NULL){
		assert(animal != animal_predateur1 && animal != animal_predateur2 && animal != animal_predateur3);
		animal = animal->suivant;
	}
	
	//Partie II exercice 3 question 1
	//Ecriture de l'ecosystème
	
	ecrire_ecosys("ecosysteme_ecriture.txt", liste_predateurs, liste_proies);
	
	//Lecture de l'ecosystème
	
	Animal* liste_proies_lue = NULL;
	Animal* liste_predateurs_lue = NULL;
	lire_ecosys("ecosysteme_ecriture.txt", &liste_predateurs_lue, &liste_proies_lue);
	
	
	//Vérifions que les écosystèmes lus et écrits sont bien les mêmes.
	
	assert(compte_animal_rec(liste_predateurs) == compte_animal_rec(liste_predateurs_lue));
	assert(compte_animal_rec(liste_proies) == compte_animal_rec(liste_proies_lue));
	
	//Il faut aussi vérifier que les elements de liste sont identiques même si les listes sont dans deux ordres différents. En fait, les listes lues sont même dans le sens inverse.
	Animal* predateur = liste_predateurs;
	Animal* proie = liste_proies;
	Animal* predateur_lu = liste_predateurs_lue;
	Animal* proie_lue = liste_proies_lue;

	//Pour les listes de predateurs
	while (predateur != NULL){
		Animal* temp_predateur_lu = predateur_lu;
		while (temp_predateur_lu != NULL) {
		    if (comparer_animaux(predateur, temp_predateur_lu) == 1) {
		        break;
		    }
		    temp_predateur_lu = temp_predateur_lu->suivant;
		}
		assert(temp_predateur_lu != NULL); //Si cette assertion n'est pas vérifiée cela signifie que un animal de liste_predateurs_lue n'est pas dans liste_predateurs
		predateur = predateur->suivant;
	}
	
	//Pour les listes de proies
	while (proie != NULL){
		Animal* temp_proie_lue = proie_lue;
		while (temp_proie_lue != NULL) {
		    if (comparer_animaux(proie, temp_proie_lue) == 1) {
		        break;
		    }
		    temp_proie_lue = temp_proie_lue->suivant;
		}
		assert(temp_proie_lue != NULL); //Si cette assertion n'est pas vérifiée cela signifie que un animal de liste_proies_lue n'est pas dans liste_proies
		proie = proie->suivant;
	}
	
	//Partie I exercice 6 question 5
	liberer_liste_animaux(liste_proies);
	liberer_liste_animaux(liste_predateurs);
	liberer_liste_animaux(liste_proies_lue);
	liberer_liste_animaux(liste_predateurs_lue);
	
	return 0;
}

