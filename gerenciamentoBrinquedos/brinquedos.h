#ifndef brinquedo_h
#define brinquedo_h

typedef struct {
    int id;
    int id_pai;
    char nome[50];
    char descricao[150];
    char link_foto[120];
    char condicoes[100];
    int situacao; // 0 disponivel, 1 emprestado, 2 em negociação
    
} Brinquedo;

Brinquedo *inicializarBrinquedos(int *capacidade, int *quantidade);
void cadastrarBrinquedo(Brinquedo **brinquedos, int *quantidade, int *capacidade, int idPai);
void salvarBrinquedos(Brinquedo *brinquedos, int quantidade);
Brinquedo *carregarBrinquedos(int *quantidade, int *capacidade);
void consultarNome(Brinquedo *brinquedos, int quantidade);
void consultarSituacao(Brinquedo *brinquedos, int quantidade);


#endif 
