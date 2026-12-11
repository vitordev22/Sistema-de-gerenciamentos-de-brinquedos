#include <stdio.h>
#include <stdlib.h>
#include "historico.h"
#include "brinquedos.h"

//gcc main.c brinquedos.c -o programa
// gcc main.c brinquedos.c historico.c -o programa
//.\programa.exe


int main() {
    Brinquedo *brinquedos;
    int quantidade, capacidade, opcao, opcaoBusca;

    brinquedos = carregarBrinquedos(&quantidade, &capacidade); //carrega os dados salvos no arquivo txt e chama, OBS: a função chama iniciarBrinquedos

    if (brinquedos==NULL) {
        printf("Erro ao inicializar o vetor brinquedos.");
        return 1;
    }

    

    do {
        printf("\n------ SISTEMA DE BRINQUEDOS ------\n");
        printf("1 - Cadastrar brinquedo\n");
        printf("2 - Buscar brinquedo\n");
        printf("3 - Visualizar historico\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                cadastrarBrinquedo(&brinquedos, &quantidade, &capacidade, 1);
                break;

            case 2:
                printf("\nBUSCAR BRINQUEDO:\n");
                printf("1 - Buscar pelo nome\n");
                printf("2 - Buscar pela situacao\n");
                printf("0 - Voltar\n");
                printf("Opcao: ");
                scanf("%d", &opcaoBusca);
                getchar();
                if (opcaoBusca == 1) {
                    consultarNome(brinquedos, quantidade);
                } else if (opcaoBusca == 2) {
                    consultarSituacao(brinquedos, quantidade);
                } else if(opcaoBusca == 0) {
                    
                } else {
                    printf("Opcao invalida.\n");
                }

                break;
            case 3:
            exibirHistorico();
            break;    
            case 0:
                salvarBrinquedos(brinquedos, quantidade);
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);
    free(brinquedos);
    return 0;
    
}