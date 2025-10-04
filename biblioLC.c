#include "biblioLC.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Livre* creer_livre(int num, char* titre, char* auteur){
	Livre* l = malloc(sizeof(Livre));
	l->num = num;
	l->titre = strdup(titre);
	l->auteur = strdup(auteur);
	return l;
}

void liberer_livre(Livre* l){
	free(l);
}

Biblio* creer_biblio(){
	Biblio* bib = malloc(sizeof(Biblio));
	bib->L = NULL;
	return bib;
}

void liberer_biblio(Biblio* b){
	Livre* aux = b->L;
	Livre* next = NULL;
	while(aux!= NULL){
		next = aux->suiv;
		liberer_livre(aux);
		aux = next;
	}
	free(b);
}

void inserer_en_tete(Biblio *b, int num, char* titre, char* auteur){
	Livre* l = creer_livre(num, titre, auteur); // Creation de l'element a inserer
	l->suiv = b->L;
	b->L= l;
}