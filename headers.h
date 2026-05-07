#ifndef HEADERS_H_INCLUDED
#define HEADERS_H_INCLUDED
int verifica_string(char a[], char b[]);// verifica se duas strings são iguais. usado em carregar_programa
void iniciar_cpu();
void busca();
void decodifica();
int executa();
int carregar_programa(char *nome_arquivo, unsigned char *memoria);// adicionar o nome do arquivo caso esteja na mesma pasta ou o caminho do mesmo
void rotina_impressao(); //faz a cpu ficar "bonita" ou seja entendivel
#endif // HEADERS_H_INCLUDED
