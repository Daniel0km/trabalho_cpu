#ifndef HEADERS_H_INCLUDED
#define HEADERS_H_INCLUDED
void iniciar_cpu();//zara todas as variaveis globais
void busca();
void decodifica();
int executa();
int carregar_programa(char *nome_arquivo, unsigned char *memoria);// adicionar o nome do arquivo caso esteja na mesma pasta ou o caminho do mesmo
void rotina_impressao(); //faz a cpu ficar "bonita" ou seja entendivel
#endif // HEADERS_H_INCLUDED
