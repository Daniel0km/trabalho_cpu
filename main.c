#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "funcoes.c"

// variaveis globais
unsigned char memoria[256];
unsigned char e;//equal to
unsigned char l;//lower them
unsigned char g;//greater than
unsigned int mbr;
unsigned short int mar;
unsigned char ir;
unsigned char ro0;
unsigned char ro1;
unsigned short int imm;
unsigned short int pc;
unsigned short int reg[8];


int main(){
    iniciar_cpu();// zera todas as variaveis
    if(carregar_programa("arquivo_teste.txt", memoria) == 1){
        int flag = 0;
        do{
            busca();
            decodifica();
            flag = executa();//O hlt já adiciona 1 a flag
            rotina_impressao();

        }while(flag==0);}
    else
        printf("a cpu nao pode operar sem um arquivo de base");
    return 0;
}

