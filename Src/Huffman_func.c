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

	/*for (uint16_t i = 0; i < 256; ++i) {
		if (tab[i] != 0) {
			printf("%c => %lu \r\n",i,tab[i]);
		}
	}*/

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
	/*printf("fonction creerfeuille \r\n");
	for (uint16_t i = 0; i < 256; ++i) {
			if ((arbre[i]->c) != 0) {
				printf(" %c => %lu \r\n",(arbre[i]->c),(arbre[i]->occurence));
			}
		}*/


}

void affichertabarbrehuffman(struct noeud * arbre [256], uint32_t taille){
	//printf("affiche arbre \r\n");
	for (uint16_t i = 0; i < taille ; ++i) {
		if ((arbre[i]->c) != 0) {
			printf("char => %c occurence => %lu code => %lu,  noeud =0x %lu  , droite =0x %lu, gauche =0x %lu ,code= %b,taille code= %lu\r\n"
					,arbre[i]->c,arbre[i]->occurence,arbre[i]->code,arbre[i],arbre[i]->droite,arbre[i]->gauche,arbre[i]->code,arbre[i]->taillecode);
		}
	}
}
void triArbre(struct noeud* arbre[256], uint32_t *taille){
	uint16_t j = 0;
	uint16_t ind_min = 0;
	struct noeud * min = arbre[0];
	struct noeud * temp ;
	while(j < *taille){
		ind_min = j;
		min = arbre[j];
		for (uint16_t i = j; i < *taille; ++i) {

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
	//printf("tri ok \r\n");

}
void decal_noeud(struct noeud* arbre[256],uint32_t *taille){
	for (uint16_t i = 1; i < *taille; ++i) {
		arbre[i-1]=arbre[i];
	}
}
void noeud_arbre(struct noeud* arbre[256],uint32_t *taille){
	triArbre(arbre,taille);
	struct noeud * new = malloc(sizeof(struct noeud));
	new->c = '!';
	new->code = 0;
	new->droite = arbre[1];
	new->gauche = arbre[0];
	new->occurence = arbre[0]->occurence + arbre[1]->occurence;
	new->taillecode = 0;
	arbre[1]=new;
	printf("new noeud   \r\n");

	decal_noeud(arbre, taille);

	*taille = *taille - 1;
	triArbre(arbre,taille);
	affichertabarbrehuffman(arbre,*taille);


}

void racine(struct noeud* arbre[256],uint32_t *taille, struct noeud ** top){
	while((*taille) != 1){
		noeud_arbre(arbre,taille);
	}
	*top = arbre[0] ;
	printf("racine\r\n");
	//printf("char => %c, noeud = 0x%lu ,droite = 0x%lu,gauche = 0x%lu \r\n",top->c,top , top->droite, top->gauche);


}

void parcourirArbre(struct noeud* ptrNoeud){
	if ((ptrNoeud->droite == NULL) && (ptrNoeud->gauche == NULL)) {
		printf("je suis une feuille\r\n");
	}
	else {
		printf("char => %c, noeud = 0x%lu ,droite = 0x%lu,gauche = 0x%lu \r\n",ptrNoeud->c,ptrNoeud ,ptrNoeud->droite,ptrNoeud->gauche);
		parcourirArbre(ptrNoeud->droite);
		parcourirArbre(ptrNoeud->gauche);
	}
}

void free_esp(struct noeud* ptrNoeud){
	if ((ptrNoeud->droite == NULL) && (ptrNoeud->gauche == NULL)) {
		free(ptrNoeud);
		printf("feuille free\r\n");

	}
	else {
		free_esp(ptrNoeud->droite);
		free_esp(ptrNoeud->gauche);
		printf("noeud free\r\n");
	}
}


void creerCode (struct noeud* ptrNoeud , uint32_t code , uint32_t taille){
	if(ptrNoeud->droite == NULL && ptrNoeud->gauche == NULL){
		ptrNoeud->taillecode = taille;
		ptrNoeud->code = code;
		printf("%c \t code :%d \t taille :%d \r\n",ptrNoeud->c ,ptrNoeud->code ,ptrNoeud->taillecode );
	}
	else{
		creerCode(ptrNoeud->droite, code<<1, taille+1);
		creerCode(ptrNoeud->gauche, (code<<1)+1, taille+1);

	}
}
