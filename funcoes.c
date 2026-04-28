#include "headers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void iniciar_cpu(){
    int i,j;
    for(i = 0; i >= 256; i++){
        memoria[i] = 0;
    }
    for(j = 0; j >= 8; j++){
        reg[j] = 0;
    }
    e = 0;
    l =0;
    g = 0;
    mbr = 0;
    mar = 0;
    ir = 0;
    ro0 = 0;
    ro1 = 0;
    imm = 0;
    pc = 0;}

void carregar_programa(unsigned char *memoria, char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    char linha[100];
    int hexa;
    char tipo;
    char texto_restante[50];

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        if (sscanf(linha, "%x;%c;%[^\n]", &hexa, &tipo, texto_restante) != 3) {
            printf("Erro de leitura: %s\n", linha);
            continue;
        }

        switch (tipo) {

            // ================= DADOS =================
            case 'd': {
                int valor_dado;
                sscanf(texto_restante, "%x", &valor_dado);

                memoria[hexa]     = (valor_dado >> 8) & 0xFF;
                memoria[hexa + 1] = valor_dado & 0xFF;
                break;
            }

            // ================= INSTRUÇÕES =================
            case 'i': {
    char mnemonico[10];
    int regX = 0, regY = 0;
    int valor_imm_z = 0;
    unsigned char opcode = 0;

    sscanf(texto_restante, "%s", mnemonico);

    // ===== GRUPO 1: sem operandos (Tamanho: 1 byte) =====
    if (strcmp(mnemonico, "hlt") == 0) opcode = 0;
    else if (strcmp(mnemonico, "nop") == 0) opcode = 1;

    if (strcmp(mnemonico, "hlt") == 0 || strcmp(mnemonico, "nop") == 0) {
        memoria[hexa] = (opcode << 3);
    }

    // ===== GRUPO 2: dois registradores (Tamanho: 2 bytes) =====
    else if (strcmp(mnemonico, "ldr") == 0  || strcmp(mnemonico, "str") == 0  ||
             strcmp(mnemonico, "add") == 0  || strcmp(mnemonico, "sub") == 0  ||
             strcmp(mnemonico, "mul") == 0  || strcmp(mnemonico, "div") == 0  ||
             strcmp(mnemonico, "cmp") == 0  || strcmp(mnemonico, "movr") == 0 ||
             strcmp(mnemonico, "and") == 0  || strcmp(mnemonico, "or") == 0   ||
             strcmp(mnemonico, "xor") == 0) {

        sscanf(texto_restante, "%*s r%d, r%d", &regX, &regY);

        if (strcmp(mnemonico, "ldr") == 0) opcode = 2;
        else if (strcmp(mnemonico, "str") == 0) opcode = 3;
        else if (strcmp(mnemonico, "add") == 0) opcode = 4;
        else if (strcmp(mnemonico, "sub") == 0) opcode = 5;
        else if (strcmp(mnemonico, "mul") == 0) opcode = 6;
        else if (strcmp(mnemonico, "div") == 0) opcode = 7;
        else if (strcmp(mnemonico, "cmp") == 0) opcode = 8;
        else if (strcmp(mnemonico, "movr") == 0) opcode = 9;
        else if (strcmp(mnemonico, "and") == 0) opcode = 10;
        else if (strcmp(mnemonico, "or")  == 0) opcode = 11;
        else if (strcmp(mnemonico, "xor") == 0) opcode = 12;

        memoria[hexa]     = (opcode << 3) | (regX & 0x07); // Byte 1: Opcode + RegX
        memoria[hexa + 1] = regY & 0x07;                   // Byte 2: RegY
    }

    // ===== GRUPO 3: um registrador (Tamanho: 2 bytes) =====
    else if (strcmp(mnemonico, "not") == 0) {
        sscanf(texto_restante, "%*s r%d", &regX);
        opcode = 13;
        memoria[hexa]     = (opcode << 3) | (regX & 0x07);
        memoria[hexa + 1] = 0; // O professor não especifica RegY, então zeramos
    }

    // ===== GRUPO 4: jumps (Tamanho: 3 bytes) =====
    else if (strcmp(mnemonico, "je") == 0  || strcmp(mnemonico, "jne") == 0 ||
             strcmp(mnemonico, "jl") == 0  || strcmp(mnemonico, "jle") == 0 ||
             strcmp(mnemonico, "jg") == 0  || strcmp(mnemonico, "jge") == 0 ||
             strcmp(mnemonico, "jmp") == 0) {

        sscanf(texto_restante, "%*s %x", &valor_imm_z);

        if (strcmp(mnemonico, "je") == 0) opcode = 14;
        else if (strcmp(mnemonico, "jne") == 0) opcode = 15;
        else if (strcmp(mnemonico, "jl") == 0) opcode = 16;
        else if (strcmp(mnemonico, "jle") == 0) opcode = 17;
        else if (strcmp(mnemonico, "jg") == 0) opcode = 18;
        else if (strcmp(mnemonico, "jge") == 0) opcode = 19;
        else if (strcmp(mnemonico, "jmp") == 0) opcode = 20;

        memoria[hexa]     = (opcode << 3);               // Byte 1: Opcode (sem Reg)
        memoria[hexa + 1] = (valor_imm_z >> 8) & 0xFF;   // Byte 2: Z (Parte Alta)
        memoria[hexa + 2] = valor_imm_z & 0xFF;          // Byte 3: Z (Parte Baixa)
    }

    // ===== GRUPO 5: reg + imediato (Tamanho: 3 bytes) =====
    else if (strcmp(mnemonico, "ld") == 0   || strcmp(mnemonico, "st") == 0   ||
             strcmp(mnemonico, "movi") == 0 || strcmp(mnemonico, "addi") == 0 ||
             strcmp(mnemonico, "subi") == 0 || strcmp(mnemonico, "muli") == 0 ||
             strcmp(mnemonico, "divi") == 0 || strcmp(mnemonico, "lsh") == 0  ||
             strcmp(mnemonico, "rsh") == 0) {

        sscanf(texto_restante, "%*s r%d, %x", &regX, &valor_imm_z);

        if (strcmp(mnemonico, "ld") == 0) opcode = 21;
        else if (strcmp(mnemonico, "st") == 0) opcode = 22;
        else if (strcmp(mnemonico, "movi") == 0) opcode = 23;
        else if (strcmp(mnemonico, "addi") == 0) opcode = 24;
        else if (strcmp(mnemonico, "subi") == 0) opcode = 25;
        else if (strcmp(mnemonico, "muli") == 0) opcode = 26;
        else if (strcmp(mnemonico, "divi") == 0) opcode = 27;
        else if (strcmp(mnemonico, "lsh") == 0) opcode = 28;
        else if (strcmp(mnemonico, "rsh") == 0) opcode = 29;

        memoria[hexa]     = (opcode << 3) | (regX & 0x07); // Byte 1: Opcode + RegX
        memoria[hexa + 1] = (valor_imm_z >> 8) & 0xFF;     // Byte 2: IMM/Z (Parte Alta)
        memoria[hexa + 2] = valor_imm_z & 0xFF;            // Byte 3: IMM/Z (Parte Baixa)
    }

    else {
        printf("Erro: Instrucao '%s' desconhecida!\n", mnemonico);
    }

    break;
}

    fclose(arquivo);
}


