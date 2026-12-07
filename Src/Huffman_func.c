/*
 * Huffman_func.c
 *
 *  Created on: Nov 30, 2026
 *      Author: user
 */



#include "Huffman_func.h"


void occurence(uint8_t* chaine, uint32_t tab[256]){
	uint16_t i = 0;
	while(chaine[i]!= '\0'){
		tab[chaine[i]]++;
		i++;
	}

	for (uint16_t i = 0; i < 256; ++i) {
		if (tab[i] != 0) {
			printf("%c => %lu \r\n",i,tab[i]);
		}
	}

}


void creerfeuille(struct noeud * arbre [256], uint32_t tab[256]){
	uint16_t j =0;
	for (uint16_t i = 0; i < 256; ++i) {
		if (tab[i]!= 0) {
			struct noeud * new_noeud = malloc(sizeof(struct noeud));
			new_noeud->c = i;
			new_noeud->code = 0;
			new_noeud->droite = NULL;
			new_noeud->gauche = NULL;
			new_noeud->occurence = tab[i];
			new_noeud->taillecode = 0;
			arbre[j]= new_noeud;
			j++;
		}


	}
	printf("fonction creerfeuille \r\n");
	for (uint16_t i = 0; i < 256; ++i) {
			if ((arbre[i]->c) != 0) {
				printf(" %c => %lu \r\n",(arbre[i]->c),(arbre[i]->occurence));
			}
		}


}

void affichertabarbrehuffman(struct noeud * arbre [256], uint32_t taille){
	printf("affichertabarbrehuffman \r\n");
	for (uint16_t i = 0; i < taille ; ++i) {
		if ((arbre[i]->c) != 0) {
			printf("char => %c occurence => %lu code => %lu  \r\n",arbre[i]->c,arbre[i]->occurence,arbre[i]->code);
		}
	}
}
void triArbre(struct noeud* arbre[256], uint32_t taille){
	uint16_t j = 0;
	uint16_t ind_min = 0;
	struct noeud * min = arbre[0];
	struct noeud * temp ;
	while(j < taille){
		ind_min = j;
		min = arbre[j];
		for (uint16_t i = j; i < taille; ++i) {

			if (min->occurence > arbre[i]->occurence) {
				min = arbre[i];
				ind_min = i;
			}

		}
		temp = min;
		arbre[ind_min] = arbre[j];
		arbre[j] = temp;
		j++;
	}
	printf("tri ok \r\n");

}
void decal_noeud(struct noeud* arbre[256],uint32_t *taille){
	for (uint16_t i = 0; i < *taille; ++i) {
		arbre[i-1]=arbre[i];
	}
}
void noeud_arbre(struct noeud* arbre[256],uint32_t *taille){
	struct noeud * new = malloc(sizeof(struct noeud));
	new->c = '!';
	new->code = 0;
	new->droite = arbre[1];
	new->gauche = arbre[0];
	new->occurence = arbre[0]->occurence + arbre[1]->occurence;
	new->taillecode = 0;
	arbre[1]=new;
	printf("new noeud ok  \r\n");
	decal_noeud(arbre, taille);
	*taille--;
}

void racine(struct noeud* arbre[256],uint32_t *taille){
	uint16_t i = 0;
	while(arbre[i]->c != 0){
		noeud_arbre(arbre,taille);
	}
	i++;
}
