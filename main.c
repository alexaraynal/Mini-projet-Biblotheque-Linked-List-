#include "biblioLC.h"
#include "entreeSortieLC.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void afficher_livre(Livre* l){
	printf("Num: %d, Titre: %s, Auteur: %s \n", l->num, l->titre, l->auteur);
}

void afficher_bib(Biblio* b){
	Livre* aux = b->L;
	while(aux){
		afficher_livre(aux);
		aux = aux->suiv;
	}
}

Livre* recherche_livre_num(Biblio* b, int num){
	Livre* aux = b->L;
	while(aux){
		if(aux->num == num){
			return aux;
		}
		aux = aux->suiv;
	}
	return NULL;
}

Livre* recherche_livre_titre(Biblio* b, char* titre){
	Livre* aux = b->L;
	while(aux){
		if(strcmp(aux->titre,titre)==0){
			return aux;
		}
		aux = aux->suiv;
	}
	return NULL;
	
}

Biblio* recherche_livres_aut(Biblio* b, char* auteur){
	Biblio* newb = creer_biblio();
	Livre* aux = b->L;
	while(aux){
		if(strcmp(aux->auteur,auteur) == 0){
			inserer_en_tete(newb, aux->num, aux->titre, aux->auteur);
		}
		aux = aux->suiv;
	}
	return newb;
}

int supprimmer_livre(Biblio**b, int num, char* titre, char* auteur){
	Livre* aux = (*b)->L;
	Livre* pred = NULL;
	while(aux){
		if((aux->num == num)&&(strcmp(aux->titre,titre)==0)&&(strcmp(aux->auteur,auteur) == 0)){
			if(pred){
				pred->suiv = aux->suiv;
			}
			else{
				(*b)->L = aux->suiv;
			}
			free(aux);
			return 0;
		}
		pred = aux;
		aux = aux->suiv;
	}
	return 1; //Pas trouve
}

Biblio* fusion(Biblio* b1, Biblio* b2){
	Livre* aux = b1->L;
	Livre* pred = NULL;
	while(aux){
		pred = aux;
		aux = aux->suiv;
	}
	pred->suiv = b2->L;
	liberer_biblio(b2);
	return b1;
}

void menu(){
	printf("1. Afficher une biblotheque \n"
			   "2. Rechercher un ouvrage par numero \n"
				"3. Rechercher un ouvrage par titre \n"
				"4. Rechercher tous les livre d'un auteur \n"
				"5. Supression d'un ouvrage \n"
				"6. Fusion de deux biblotheques \n"
				"7. Recherche des ouvrages avec plusiers exemplaires \n"
				"0. Sortir \n");
}


int main(int argc, char** argv){
	Biblio* B = NULL;
	//Lecture du fichier
	int flag = 1;
	if(argc != 3){
		printf("Format incorrect\n");
	}else{
		char* nomfic = argv[1];
		int n;

		if(sscanf(argv[2], "%d", &n) == 1){
			B = charger_n_entrees(nomfic,n);
			if (B == NULL) {
            	printf("Erreur lors du chargement de la bibliotheque.\n");
        	} else {
            	flag = 0; // succès
        	}
		}else{
			printf("Erreur en lecteur de nb de lignes \n");
		}
		
	}

	if(flag ==0){
		//Menu
		int rep;

		do{
			menu();
			scanf("%d", &rep);
			while(getchar() != '\n');
			system("cls");
			switch(rep){

			//Affichage
			case 1:
				printf("Affichage: \n");
				afficher_bib(B);
				break;

			//Recherche par numero
			case 2:{

				int num;
				Livre* l = NULL;
				printf("Recherche d'un ouvrage par numero \n");
				printf("Entrez le numero d'ouvrage: ");
				if (scanf("%d", &num) == 1) {
                	l = recherche_livre_num(B, num);
                	if (l) {
                    	printf("Livre trouve !\n");
                    	afficher_livre(l);
                	} else {
                    	printf("Livre non trouve.\n");
                	}
            	} else {
                	printf("Erreur de lecture, veuillez ressayer\n");
            	}
            	while(getchar() != '\n');

				break;
			}

			//Recherche par titre
			case 3:{

				char titre[256];
				Livre* l = NULL;
				printf("Recherche d'un ouvrage par titre \n");
				printf("Entrez le titre d'ouvrage: ");
				if (fgets(titre, 256, stdin)) {
					size_t len = strlen(titre);
    				if (len > 0 && titre[len-1] == '\n') {
        				titre[len-1] = '\0';
    				}
                	l = recherche_livre_titre(B, titre);
                	if(l){
                    	printf("Livre trouve !\n");
                    	afficher_livre(l);
                	} else {
                    	printf("Livre non trouve.\n");
                	}
            	} else {
                	printf("Erreur de lecture, veuillez ressayer\n");
            	}

				break;
			}

			//Recherche de tous les livres du meme auteur
			case 4:{
				char auteur[256];
				Biblio* BA = NULL;
				printf("Recherche des ouvrages d'un auteur \n");
				printf("Entrez le nom de l'auteur: ");
				if (fgets(auteur, 256, stdin)) {
					size_t len = strlen(auteur);
					if (len > 0 && auteur[len-1] == '\n') {
        				auteur[len-1] = '\0';
    				}
                	BA = recherche_livres_aut(B, auteur);
                	if(BA->L){
                    	printf("Livre de l'auteur trouves:\n");
                    	afficher_bib(BA);
                	} else {
                    	printf("Aucun livre trouve.\n");
                	}
            	} else {
                	printf("Erreur de lecture, veuillez ressayer\n");
            	}
				break;
			}

			//Supression d'un ouvrage
			case 5:{
				
				char auteur[256], titre[256];
				int num;
				printf("Supression d'un livre: \n");
				printf("Entrez le num du livre: ");
				if (scanf("%d", &num) != 1) {
					break;
				} 
				while(getchar() != '\n');
				printf("Entrez le nom de l'auteur: ");
				if (fgets(auteur, 256, stdin)) {
					size_t len = strlen(auteur);
					if (len > 0 && auteur[len-1] == '\n') {
        				auteur[len-1] = '\0';
    				}
    				printf("Entrez le titre du livre: ");
    				if(fgets(titre, 256, stdin)) {
    					size_t len = strlen(titre);
						if (len > 0 && titre[len-1] == '\n') {
        					titre[len-1] = '\0';
    					}
	                	if(supprimmer_livre(&B, num, titre, auteur) == 0){
	                    	printf("Livre trouve et supprime:\n");
	                    	afficher_bib(B);
	                	} else {
	                    	printf("Aucun livre trouve.\n");
	                	}
	                }
            	} else {
                	printf("Erreur de lecture, veuillez ressayer\n");
            	}
				break;

			}

			//Fusion de deux biblotheques
			case 6:
				break;

			//Recherche des ouvrage avec plusiers exemplaires
			case 7:
				break;

			case 0:
				printf("En train de sortir \n");
				break;
			default:
				printf("Entree non-valide \n");
				break;	
			}

		}while(rep != 0);
	}
	
}