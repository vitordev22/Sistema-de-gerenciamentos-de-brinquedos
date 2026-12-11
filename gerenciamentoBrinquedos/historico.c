#include <stdio.h>
#include <time.h>
#include "historico.h"

//time(NULL) => Obtem o horario atual do sistema
// localtime => converte o horario para data e hora local
// strftime => formata data e hora para string
void registrarHistorico(const char *mensagem) {
    FILE *arquivo;
    time_t agora;
    struct tm *dataHora;
    char horario[30];

    arquivo = fopen("historico.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de historico!\n");
        return;
    }

    // Pegar a data e a hora
    agora = time(NULL);
    dataHora = localtime(&agora);

    if (dataHora != NULL && strftime(horario, sizeof(horario), "%d/%m/%Y %H:%M:%S", dataHora) > 0) {
        fprintf(arquivo, "[%s] %s\n", horario, mensagem);

    } else {
        fprintf(arquivo, "[Data e horario indisponiveis] %s\n", mensagem);
    }

    fclose(arquivo);
}

// abre o arquivo e ler as informações
void exibirHistorico(void) {
    FILE *arquivo;
    char linha[200];
    int encontrou=0;

    arquivo = fopen("historico.txt", "r");

    if (arquivo == NULL) {
        printf("Nenhum hsitorico encontrado!");
        return;
    }

    printf("\nHISTORICO DE ATIVIDADES:\n");
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        printf("%s", linha);
        encontrou = 1;
    }
    if (encontrou==0) {
        printf("Nenhuma atividade registrada.\n");
    }
    fclose(arquivo);
}