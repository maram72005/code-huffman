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
uint32_t taille = 5;
struct noeud* top;

int main(void)
{
	FPU_Init();
	GPIO_Init();
	USART2_Init();
	SYSTICK_Init();
	printf("-------------------------------------------------------\r\n");
	//printf("char => %c, noeud = 0x%lu ,droite = 0x%lu,gauche = 0x%lu \r\n",top->c,top , top->droite, top->gauche);
	occurence("aaaaabbbbcccdde", tabCaractere);
	creerfeuille(arbrehuffman,tabCaractere);
	racine(arbrehuffman,&taille,&top);
	//affichertabarbrehuffman(arbrehuffman, taille);
	parcourirArbre(top);
	free_esp(top);
	creerCode (top ,0,0);










	while(1){
		SYSTICK_Delay(1000);
		GPIOA->ODR ^= 1<<5;
		//printf("Hello\r\n");
	}
}
