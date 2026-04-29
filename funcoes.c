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


void busca() {
    mar = pc;
    // Puxa os 3 bytes consecutivamente
    mbr = memoria[mar];
    mar++;
    mbr = (mbr << 8) + memoria[mar];//empurra pra caber mais um bayte
    mar++;
    mbr = (mbr << 8) + memoria[mar];
}

void decodifica() {
    // Isola exatamente os 5 bits do Opcode no IR
    ir = mbr >> 19;
    // Extrai os operandos dependendo do grupo da instrução
    if (ir >= 2 && ir <= 12) {//grupo 2
        // Grupo ULA
        ro0 = (mbr << 13) >> 29;
        ro1 = (mbr << 16) >> 29;
    }
    else if (ir == 13) {//grupo 3
        // not
        ro0 = (mbr << 13) >> 29;
    }
    else if (ir >= 14 && ir <= 20) {//grupo 4
        // Jumps
        imm = mbr & 0xFFFF;
    }
    else if (ir >= 21 && ir <= 29) {//grupo 5
        // Imediatos e Memória
        ro0 = (mbr << 13) >> 29;
        imm = mbr & 0xFFFF;
    }
}

int executa() {
    // Como estamos na Abordagem 1, 'ir' já contém o Opcode (0 a 29)
    switch (ir) {

        // ==========================================
        // GRUPO 1: Sem operandos (Tamanho: 1 byte)
        // ==========================================
        case 0: // hlt
            pc += 1;
            return 1; // Retorna 1 para avisar o main() que a máquina deve parar [cite: 102]

        case 1: // nop
            pc += 1; // Não faz nada, só avança o PC [cite: 106]
            break;

        // ==========================================
        // GRUPO 2: ULA e Registradores (Tamanho: 2 bytes)
        // ==========================================
        case 2: // ldr rX, rY (rX = *rY) [cite: 110]
            mar = reg[ro1]; // MAR recebe o endereço salvo em rY
            mbr = memoria[mar];
            mar++;
            mbr = (mbr << 8) | memoria[mar]; // Lê 16 bits da memória
            reg[ro0] = mbr; // Salva no rX
            pc += 2;
            break;

        case 3: // str rX, rY (*rY = rX) [cite: 113]
            mar = reg[ro1];
            // Guarda rX (16 bits) na memória quebrando em dois bytes
            memoria[mar] = (reg[ro0] >> 8) & 0xFF; // Parte Alta
            memoria[mar + 1] = reg[ro0] & 0xFF;    // Parte Baixa
            pc += 2;
            break;

        case 4: // add rX, rY [cite: 116]
            reg[ro0] = reg[ro0] + reg[ro1];
            pc += 2;
            break;

        case 5: // sub rX, rY [cite: 119]
            reg[ro0] = reg[ro0] - reg[ro1];
            pc += 2;
            break;

        case 6: // mul rX, rY [cite: 122]
            reg[ro0] = reg[ro0] * reg[ro1];
            pc += 2;
            break;

        case 7: // div rX, rY [cite: 125]
            if (reg[ro1] != 0) { // Prevenção básica contra divisão por zero
                reg[ro0] = reg[ro0] / reg[ro1];
            }
            pc += 2;
            break;

        case 8: // cmp rX, rY [cite: 128]
            // Atualiza as flags E, L e G [cite: 129, 142, 143]
            if (reg[ro0] == reg[ro1]) e = 1; else e = 0;
            if (reg[ro0] < reg[ro1])  l = 1; else l = 0;
            if (reg[ro0] > reg[ro1])  g = 1; else g = 0;
            pc += 2;
            break;

        case 9: // movr rX, rY [cite: 144]
            reg[ro0] = reg[ro1];
            pc += 2;
            break;

        case 10: // and rX, rY [cite: 145]
            reg[ro0] = reg[ro0] & reg[ro1];
            pc += 2;
            break;

        case 11: // or rX, rY [cite: 146]
            reg[ro0] = reg[ro0] | reg[ro1];
            pc += 2;
            break;

        case 12: // xor rX, rY [cite: 147]
            reg[ro0] = reg[ro0] ^ reg[ro1];
            pc += 2;
            break;

        case 13: // not rX [cite: 148]
            reg[ro0] = ~reg[ro0]; // Operador lógico NOT Bit-a-Bit no C
            pc += 2;
            break;

        // ==========================================
        // GRUPO 3: Desvios/Jumps (Tamanho: 3 bytes)
        // ==========================================
        case 14: // je Z [cite: 149]
            if (e == 1) pc = imm; else pc += 3;
            break;

        case 15: // jne Z [cite: 152]
            if (e == 0) pc = imm; else pc += 3;
            break;

        case 16: // jl Z [cite: 161]
            if (l == 1) pc = imm; else pc += 3;
            break;

        case 17: // jle Z [cite: 162]
            if (e == 1 || l == 1) pc = imm; else pc += 3;
            break;

        case 18: // jg Z [cite: 163]
            if (g == 1) pc = imm; else pc += 3;
            break;

        case 19: // jge Z [cite: 164]
            if (e == 1 || g == 1) pc = imm; else pc += 3;
            break;

        case 20: // jmp Z [cite: 167]
            pc = imm; // Salto incondicional, pula direto sem testar nada
            break;

        // ==========================================
        // GRUPO 4: Memória e Imediatos (Tamanho: 3 bytes)
        // ==========================================
        case 21: // ld rX, Z [cite: 168-171]
            mar = imm;
            mbr = memoria[mar];
            mar++;
            mbr = (mbr << 8) | memoria[mar]; // Lê 16 bits
            reg[ro0] = mbr;
            pc += 3;
            break;

        case 22: // st rX, Z [cite: 174-175]
            mar = imm;
            memoria[mar] = (reg[ro0] >> 8) & 0xFF; // Guarda Parte Alta
            memoria[mar + 1] = reg[ro0] & 0xFF;    // Guarda Parte Baixa
            pc += 3;
            break;

        case 23: // movi rX, IMM [cite: 178]
            reg[ro0] = imm;
            pc += 3;
            break;

        case 24: // addi rX, IMM [cite: 181]
            reg[ro0] = reg[ro0] + imm;
            pc += 3;
            break;

        case 25: // subi rX, IMM [cite: 184]
            reg[ro0] = reg[ro0] - imm;
            pc += 3;
            break;

        case 26: // muli rX, IMM [cite: 187]
            reg[ro0] = reg[ro0] * imm;
            pc += 3;
            break;

        case 27: // divi rX, IMM [cite: 190]
            if (imm != 0) {
                reg[ro0] = reg[ro0] / imm;
            }
            pc += 3;
            break;

        case 28: // lsh rX, IMM [cite: 192]
            reg[ro0] = reg[ro0] << imm;
            pc += 3;
            break;

        case 29: // rsh rX, IMM [cite: 195]
            reg[ro0] = reg[ro0] >> imm;
            pc += 3;
            break;

        // ==========================================
        // TRATAMENTO DE ERRO
        // ==========================================
        default:
            printf("Erro fatal de execucao: Opcode %d desconhecido no PC: %04X\n", ir, pc);
            return 1; // Para o laço da máquina para não entrar em loop infinito lendo lixo
    }

    return 0; // Se executou qualquer instrução com sucesso, retorna 0 para a máquina continuar
}


int carregar_programa(char *nome_arquivo, unsigned char *memoria) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        return 0; // Falhou, retorna 0
    }
    char linha[100];
    int hexa;
    char tipo;
    char texto_restante[50];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        // Se a linha não tiver o formato "endereço;tipo;conteúdo", ignora
        if (sscanf(linha, "%x;%c;%[^\n]", &hexa, &tipo, texto_restante) != 3) continue;

        if (tipo == 'd') { // É UM DADO
            int valor_dado;
            sscanf(texto_restante, "%x", &valor_dado);
            memoria[hexa] = (valor_dado >> 8) & 0xFF; // Parte Alta
            memoria[hexa + 1] = valor_dado & 0xFF;    // Parte Baixa
        }
        else if (tipo == 'i') { // É UMA INSTRUÇÃO (Mnemônico)
            char mnemonico[10];
            int regX = 0, regY = 0, valor_imm_z = 0;
            unsigned char opcode = 0;

            sscanf(texto_restante, "%s", mnemonico);

            // Mapeando Opcodes Exatos de 0 a 29
            if (strcmp(mnemonico, "hlt") == 0) opcode = 0;
            else if (strcmp(mnemonico, "nop") == 0) opcode = 1;
            else if (strcmp(mnemonico, "ldr") == 0) opcode = 2;
            else if (strcmp(mnemonico, "str") == 0) opcode = 3;
            else if (strcmp(mnemonico, "add") == 0) opcode = 4;
            else if (strcmp(mnemonico, "sub") == 0) opcode = 5;
            else if (strcmp(mnemonico, "mul") == 0) opcode = 6;
            else if (strcmp(mnemonico, "div") == 0) opcode = 7;
            else if (strcmp(mnemonico, "cmp") == 0) opcode = 8;
            else if (strcmp(mnemonico, "movr") == 0) opcode = 9;
            else if (strcmp(mnemonico, "and") == 0) opcode = 10;
            else if (strcmp(mnemonico, "or") == 0) opcode = 11;
            else if (strcmp(mnemonico, "xor") == 0) opcode = 12;
            else if (strcmp(mnemonico, "not") == 0) opcode = 13;
            else if (strcmp(mnemonico, "je") == 0) opcode = 14;
            else if (strcmp(mnemonico, "jne") == 0) opcode = 15;
            else if (strcmp(mnemonico, "jl") == 0) opcode = 16;
            else if (strcmp(mnemonico, "jle") == 0) opcode = 17;
            else if (strcmp(mnemonico, "jg") == 0) opcode = 18;
            else if (strcmp(mnemonico, "jge") == 0) opcode = 19;
            else if (strcmp(mnemonico, "jmp") == 0) opcode = 20;
            else if (strcmp(mnemonico, "ld") == 0) opcode = 21;
            else if (strcmp(mnemonico, "st") == 0) opcode = 22;
            else if (strcmp(mnemonico, "movi") == 0) opcode = 23;
            else if (strcmp(mnemonico, "addi") == 0) opcode = 24;
            else if (strcmp(mnemonico, "subi") == 0) opcode = 25;
            else if (strcmp(mnemonico, "muli") == 0) opcode = 26;
            else if (strcmp(mnemonico, "divi") == 0) opcode = 27;
            else if (strcmp(mnemonico, "lsh") == 0) opcode = 28;
            else if (strcmp(mnemonico, "rsh") == 0) opcode = 29;

            // ===== Montagem na Memória baseada no Tamanho =====
            if (opcode >= 0 && opcode <= 1) {
                // 1 byte
                memoria[hexa] = (opcode << 3);
            }
            else if (opcode >= 2 && opcode <= 12) {
                // 2 bytes (Grupo ULA: rX, rY)
                sscanf(texto_restante, "%*s r%d, r%d", &regX, &regY);
                memoria[hexa] = (opcode << 3) | (regX & 0x07);
                memoria[hexa + 1] = (regY & 0x07);
            }
            else if (opcode == 13) {
                // 2 bytes (Grupo Not: rX)
                sscanf(texto_restante, "%*s r%d", &regX);
                memoria[hexa] = (opcode << 3) | (regX & 0x07);
                memoria[hexa + 1] = 0;
            }
            else if (opcode >= 14 && opcode <= 20) {
                // 3 bytes (Grupo Jumps: Endereço Z)
                sscanf(texto_restante, "%*s %x", &valor_imm_z);
                memoria[hexa] = (opcode << 3);
                memoria[hexa + 1] = (valor_imm_z >> 8) & 0xFF;
                memoria[hexa + 2] = valor_imm_z & 0xFF;
            }
            else if (opcode >= 21 && opcode <= 29) {
                // 3 bytes (Grupo Memória: rX, Endereço Z)
                sscanf(texto_restante, "%*s r%d, %x", &regX, &valor_imm_z);
                memoria[hexa] = (opcode << 3) | (regX & 0x07);
                memoria[hexa + 1] = (valor_imm_z >> 8) & 0xFF;
                memoria[hexa + 2] = valor_imm_z & 0xFF;
            }
        }
    }

    fclose(arquivo);
    return 1; // Sucesso
}
void rotina_impressao() {
    // Imprime os registradores formatados em hexadecimal [cite: 693-724]
    printf("\nCPU:\n");
    printf("R0: \t%04X\tR1: \t%04X\tR2: \t%04X\tR3: \t%04X\n", reg[0], reg[1], reg[2], reg[3]);
    printf("R4: \t%04X\tR5: \t%04X\tR6: \t%04X\tR7: \t%04X\n", reg[4], reg[5], reg[6], reg[7]);

    // MBR tem 32 bits (8 digitos), MAR, IMM e PC tem 16 bits (4 digitos)
    printf("MBR:\t%08X\tMAR:\t%04X\tIMM:\t%04X\tPC: \t%04X\n", mbr, mar, imm, pc);

    // IR, RO0, RO1, E, L, G são menores
    printf("IR: \t%02X\t\tRO0:\t%X\t\tRO1:\t%X\n", ir, ro0, ro1);
    printf("E:  \t%X\t\tL:  \t%X\t\tG:  \t%X\n", e, l, g);

    // Imprime o mapa de memória 16x16 [cite: 725-728]
    printf("\nMemória:\n");
    printf("   00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");

    for (int i = 0; i < 256; i += 16) {
        printf("%02X ", i); // Imprime o cabeçalho da linha (00, 10, 20... F0)

        for (int j = 0; j < 16; j++) {
            printf("%02X ", memoria[i + j]); // Imprime o conteúdo do byte
        }
        printf("\n"); // Pula de linha a cada 16 bytes
    }

    // Pausa exigida pelo trabalho [cite: 729-730]
    printf("\nPressione ENTER para iniciar o proximo ciclo de maquina ou aperte CTRL+C para finalizar a execucao do trabalho.\n");

    // Limpa o buffer do teclado e espera o usuário apertar ENTER
    while(getchar() != '\n');
}
