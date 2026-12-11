#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "brinquedos.h"
#include "historico.h"

// F1, F6 e F7

Brinquedo *inicializarBrinquedos(int *capacidade, int *quantidade) {
    Brinquedo *brinquedos;
    *capacidade = 3;
    *quantidade = 0;
    brinquedos = malloc(*capacidade *sizeof(Brinquedo));
    if (brinquedos == NULL) {
        return NULL;
    }
    return brinquedos;

}

void cadastrarBrinquedo(Brinquedo **brinquedos, int *quantidade, int *capacidade, int idPai) {
    int novoTam = *capacidade;
    char mensagem[100];
    Brinquedo *temp;
    if (*quantidade >= *capacidade) {
        novoTam += 2;
        temp = realloc(*brinquedos, novoTam * sizeof(Brinquedo));
        if (temp == NULL) {
            printf("Error! Sem memoria.");
            return;
        }
        *capacidade = novoTam;
        *brinquedos = temp;
    }

    (*brinquedos)[*quantidade].id = 1+*quantidade;
    (*brinquedos)[*quantidade].id_pai = idPai;

    
    printf("Informe o nome: ");
    fgets((*brinquedos)[*quantidade].nome, 50, stdin);
    (*brinquedos)[*quantidade].nome[strcspn((*brinquedos)[*quantidade].nome, "\n")] = '\0'; // remove o \n pra não gerar linhas desnecessarias no arquivo

    printf("Informe a descricao: ");
    fgets((*brinquedos)[*quantidade].descricao, 150, stdin);
    (*brinquedos)[*quantidade].descricao[strcspn((*brinquedos)[*quantidade].descricao, "\n")] = '\0';

    printf("Link de fotos: ");
    fgets((*brinquedos)[*quantidade].link_foto,120, stdin);
    (*brinquedos)[*quantidade].link_foto[strcspn((*brinquedos)[*quantidade].link_foto, "\n")] = '\0';

    printf("Descreva a condicao do brinquedo: ");
    fgets((*brinquedos)[*quantidade].condicoes, 100, stdin);
    (*brinquedos)[*quantidade].condicoes[strcspn((*brinquedos)[*quantidade].condicoes, "\n")] = '\0';

    (*brinquedos)[*quantidade].situacao = 0;

    sprintf(mensagem, "O brinquedo %s foi cadastrado.", (*brinquedos)[*quantidade].nome); // armazena a mensagem com nome do brinquedo

    registrarHistorico(mensagem);

    (*quantidade)++;

}

// Salvar os brinquedos cadastrados em um arquivo
void salvarBrinquedos(Brinquedo *brinquedos, int quantidade) {
    FILE *arquivo;
    int i;

    arquivo = fopen("brinquedos.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!");
        return;
    }

    for (i=0; i<quantidade;i++) {
        fprintf(arquivo, "%d\n", brinquedos[i].id);
        fprintf(arquivo, "%d\n", brinquedos[i].id_pai);
        fprintf(arquivo, "%s\n", brinquedos[i].nome);
        fprintf(arquivo, "%s\n", brinquedos[i].descricao);
        fprintf(arquivo, "%s\n", brinquedos[i].link_foto);
        fprintf(arquivo, "%s\n", brinquedos[i].condicoes);
        fprintf(arquivo, "%d\n", brinquedos[i].situacao);

    }

    fclose(arquivo);
    //printf("Brinquedos salvos com sucesso!");
}

Brinquedo *carregarBrinquedos(int *quantidade, int *capacidade) {
    FILE *arquivo;
    Brinquedo *brinquedos, *temp;
    Brinquedo novo;
    int novoTam;
    char linha[50];

    brinquedos = inicializarBrinquedos(capacidade, quantidade);

    if (brinquedos == NULL) {
        return NULL;
    }

    arquivo = fopen("brinquedos.txt", "r");
    if (arquivo == NULL) {
        printf("Arquivo nao encontrado. Iniciando vazio.");
        return brinquedos;
    }

    // Leitura do arquivo
    // A identificação de um brinquedo ocorre devido a organização, ou seja, ler as 7 linhas e dps adiciona esse brinquedo a um vetor, e dps volta o while e faz a leitura de outro brinquedo
    while (fgets(linha, 50, arquivo) != NULL) {
        if (sscanf(linha, "%d", &novo.id) != 1) {
            break;
        }
        if (fgets(linha, 50, arquivo) == NULL ||
            sscanf(linha, "%d", &novo.id_pai) != 1) {
            break;
        }

        if (fgets(novo.nome, sizeof(novo.nome), arquivo) == NULL) break; // lendo o nome
        novo.nome[strcspn(novo.nome, "\n")] = '\0'; // tirando o \n

        if (fgets(novo.descricao, sizeof(novo.descricao), arquivo) == NULL) break; // calcula o tamanho com sizeof
        novo.descricao[strcspn(novo.descricao, "\n")] = '\0';

        if (fgets(novo.link_foto, sizeof(novo.link_foto), arquivo) == NULL) break;
        novo.link_foto[strcspn(novo.link_foto, "\n")] = '\0';

        if (fgets(novo.condicoes, sizeof(novo.condicoes), arquivo) == NULL) break;
        novo.condicoes[strcspn(novo.condicoes, "\n")] = '\0';

        if (fgets(linha, 50, arquivo) == NULL ||
            sscanf(linha, "%d", &novo.situacao) != 1) {
            break;
        }

        // armazenando o brinquedo em um vetor
        if (*quantidade >= *capacidade) {
            novoTam = *capacidade + 2;
            temp = realloc(brinquedos, novoTam * sizeof(Brinquedo));
            if (temp == NULL) {
                printf("Error! Sem memoria.");
                free(brinquedos);
                fclose(arquivo);
                return NULL;
            }
            brinquedos = temp;
            *capacidade = novoTam;
        }
        brinquedos[*quantidade] = novo;
        (*quantidade)++;
    }
    fclose(arquivo);
    return brinquedos;
}

void consultarNome(Brinquedo *brinquedos, int quantidade) {
    char nomeBusca[50];
    int i, encontrou = 0;

    printf("\nInforme o nome do brinquedo: ");
    fgets(nomeBusca, 50, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    for (i=0; i<quantidade; i++) {
        if (strstr(brinquedos[i].nome, nomeBusca) != NULL) { // busca a palavra dentro da frase
            printf("\nBrinquedo encontrado!\n");
            printf("ID: %d\n", brinquedos[i].id);
            printf("Nome: %s\n", brinquedos[i].nome);
            printf("Descricao: %s\n", brinquedos[i].descricao);
            printf("Link da foto: %s\n", brinquedos[i].link_foto);
            printf("Condicoes: %s\n", brinquedos[i].condicoes);
            printf("Situacao: ");
            if (brinquedos[i].situacao == 0) {
                printf("Disponivel\n");
            }
            else if (brinquedos[i].situacao == 1) {
                printf("Emprestado\n");
            }
            else if (brinquedos[i].situacao == 2) {
                printf("Em negociacao\n");
            }
            encontrou = 1;

        }
    }

    if (encontrou == 0) {
        printf("Nenhum brinquedo encontrado!\n"); 
    }
}

void consultarSituacao(Brinquedo *brinquedos, int quantidade) {
    int situacao, i, encontrou=0, c;

    printf("\nCONSULTAR POR SITUACAO:\n");
    printf("0 - Disponivel\n");
    printf("1 - Emprestado\n");
    printf("2 - Em negociacao\n");
    printf("Escolha a situacao: ");

    if (scanf("%d", &situacao) != 1) { // verifica se leu um numero, se não entra no if
        printf("Opcao invalida!\n");

        while ((c = getchar()) != '\n' && c != EOF); // limpa o buffer do teclado, com getchar lendo um caracter por vez, pra não dar b.o em outros comandos
        return;
    }

    while ((c = getchar()) != '\n' && c != EOF); // limpar o buffer deixando pelo \n

    if (situacao < 0 || situacao > 2) { // verifica se é uma opcao valida
        printf("Situacao invalida!\n");
        return;
    }

    for (i = 0; i < quantidade; i++) { // procura o brinquedo
        if (brinquedos[i].situacao == situacao) {
            printf("\nBRINQUEDO ENCONTRADO!\n");
            printf("ID: %d\n", brinquedos[i].id);
            printf("Nome: %s\n", brinquedos[i].nome);
            printf("Descricao: %s\n", brinquedos[i].descricao);
            printf("Link da foto: %s\n", brinquedos[i].link_foto);
            printf("Condicoes: %s\n", brinquedos[i].condicoes);

            if (brinquedos[i].situacao == 0) {
                printf("Situacao: Disponivel\n");
            }
            else if (brinquedos[i].situacao == 1) {
                printf("Situacao: Emprestado\n");
            }
            else {
                printf("Situacao: Em negociacao\n");
            }
            encontrou = 1;
        }
    }
    if (encontrou == 0) {
        printf("\nNenhum brinquedo encontrado nessa situacao!\n");
    }
}