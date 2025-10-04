#include "entreeSortieLC.h"
#include "biblioLC.h"
#include <stdio.h>
#include <stdlib.h>

Biblio* charger_n_entrees(char* nomfic, int n){
	char ligne[256];
	char titre[256], auteur[256];
	int num;
	FILE* fic = fopen(nomfic, "r"); //r pour read
	if(fic == NULL){
		printf("Probleme d'ouverture de fichier \n");
		return 0;
	}
	Biblio* b = creer_biblio();
	int i = 0;
	while (i < n && fgets(ligne, sizeof(ligne), fic) != NULL) {
	    if (sscanf(ligne, "%d %255s %255s", &num, titre, auteur) == 3) {
	        inserer_en_tete(b, num, titre, auteur);
	        i++;
	    } else {
	        printf("Format de ligne incorrect \n");
	        fclose(fic);
	        return NULL;
	    }
	}
	fclose(fic);
	return b;
}

void enregistrer_biblio(Biblio *b, char* nomfic){
	int i =0 ;
	FILE* fic = fopen(nomfic, "w");
	if(fic == NULL){
		printf("Probleme d'ouverture de fichier \n");
	}
	else{
		fputs("Debut Fichier \n", fic);

		//On traverse la biblotheque et on l'imprime en nomfic
		Livre* aux = b->L;
		while(aux){
			fprintf(fic, "%d %s %s", aux->num, aux->titre, aux->auteur);
			fputc('/n',fic);
			aux = aux->suiv;
		}
		fclose(fic);

	}
	


}