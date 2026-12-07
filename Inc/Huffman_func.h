/*
 * Huffman_func.h
 *
 *  Created on: Nov 30, 2026
 *      Author: user
 */

#ifndef HUFFMAN_FUNC_H_
#define HUFFMAN_FUNC_H_


#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <stm32f446xx.h>
#include "main.h"

struct noeud {
	uint8_t c;
	uint32_t occurence;
	uint32_t code ;
	uint32_t taillecode;
	struct noeud *gauche ,*droite;
};

void occurence(uint8_t* chaine, uint32_t tab[256]);
void creerfeuille(struct noeud * arbre [256], uint32_t tab[256]);
void affichertabarbrehuffman(struct noeud * arbre [256], uint32_t taille);
void triArbre(struct noeud* arbre[256], uint32_t *taille);
void decal_noeud(struct noeud* arbre[256],uint32_t *taille);
void noeud_arbre(struct noeud* arbre[256],uint32_t *taille);
void racine(struct noeud* arbre[256],uint32_t *taille, struct noeud ** top);
void parcourirArbre(struct noeud* ptrNoeud);
void free_esp(struct noeud* ptrNoeud);
void creerCode (struct noeud* ptrNoeud , uint32_t code , uint32_t taille);

#endif /* HUFFMAN_FUNC_H_ */
