#include <stdint.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "Huffman_func.h"





uint32_t tabCaractere[256];
struct noeud* arbrehuffman[256];
uint32_t taille = 15;
//struct noeud *racine;

int main(void)
{
	FPU_Init();
	GPIO_Init();
	USART2_Init();
	SYSTICK_Init();
	occurence("aaaaabbbbcccdde", tabCaractere);
	creerfeuille(arbrehuffman,tabCaractere);
	//affichertabarbrehuffman(arbrehuffman, taille);
	triArbre(arbrehuffman, taille);
	//affichertabarbrehuffman(arbrehuffman, taille);
	noeud_arbre(arbrehuffman, &taille);
	affichertabarbrehuffman(arbrehuffman, taille);
	racine(arbrehuffman,&taille);
	affichertabarbrehuffman(arbrehuffman, taille);









	while(1){
		SYSTICK_Delay(1000);
		GPIOA->ODR ^= 1<<5;
		//printf("Hello\r\n");
	}
}
