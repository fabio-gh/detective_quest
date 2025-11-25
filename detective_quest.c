#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 10


//Estruturas


//Cômodo da mansão
typedef struct Sala {
    char nome[50];
    struct Sala *esq, *dir;
} Sala;

//BST de pistas
typedef struct PistaNode {
    char pista[50];
    struct PistaNode *esq, *dir;
} PistaNode;

//Par
typedef struct HashNode {
    char pista[50];
    char suspeito[50];
    struct HashNode *prox;
} HashNode;

//Tabela Hash
HashNode* tabelaHash[HASH_SIZE];


//Funções auxiliares
int hash(const char *str) {
    int h = 0;
    for (int i = 0; str[i] != '\0'; i++)
        h = (h * 31 + str[i]) % HASH_SIZE;
    return h;
}


//criarSala
Sala* criarSala(const char *nome) {
    Sala *nova = (Sala *) malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    nova->esq = nova->dir = NULL;
    return nova;
}


//inserirPista
PistaNode* inserirPista(PistaNode *raiz, const char *pista) {
    if (raiz == NULL) {
        PistaNode *novo = (PistaNode *) malloc(sizeof(PistaNode));
        strcpy(novo->pista, pista);
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (strcmp(pista, raiz->pista) < 0)
        raiz->esq = inserirPista(raiz->esq, pista);
    else if (strcmp(pista, raiz->pista) > 0)
        raiz->dir = inserirPista(raiz->dir, pista);

    return raiz;
}

//Percorrer BST 
void exibirPistas(PistaNode *raiz) {
    if (raiz == NULL) return;
    exibirPistas(raiz->esq);
    printf("- %s\n", raiz->pista);
    exibirPistas(raiz->dir);
}


//inserirNaHash
void inserirNaHash(const char *pista, const char *suspeito) {
    int idx = hash(pista);
    HashNode *novo = (HashNode*) malloc(sizeof(HashNode));

    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);

    novo->prox = tabelaHash[idx];
    tabelaHash[idx] = novo;
}


//encontrarSuspeito
const char* encontrarSuspeito(const char *pista) {
    int idx = hash(pista);
    HashNode *atual = tabelaHash[idx];

    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0)
            return atual->suspeito;
        atual = atual->prox;
    }
    return NULL;
}


//Função
const char* pistaDaSala(const char *sala) {
    if (strcmp(sala, "Hall") == 0) return "Pegada de lama";
    if (strcmp(sala, "Biblioteca") == 0) return "Livro rasgado";
    if (strcmp(sala, "Cozinha") == 0) return "Faca faltando";
    if (strcmp(sala, "Escritorio") == 0) return "Documento queimado";
    if (strcmp(sala, "Porão") == 0) return "Luvas sujas de óleo";
    return NULL;
}


//ExplorarSalas
void explorarSalas(Sala *salaAtual, PistaNode **bst) {
    if (!salaAtual) return;

    printf("\nVocê entrou na sala: %s\n", salaAtual->nome);

    const char *pista = pistaDaSala(salaAtual->nome);
    if (pista) {
        printf("Pista encontrada: %s\n", pista);
        *bst = inserirPista(*bst, pista);
    }

    char opcao;
    printf("Deseja ir para Esquerda (e), Direita (d) ou Sair (s)? ");
    scanf(" %c", &opcao);

    if (opcao == 'e')
        explorarSalas(salaAtual->esq, bst);
    else if (opcao == 'd')
        explorarSalas(salaAtual->dir, bst);
    else
        printf("Encerrando exploração...\n");
}


//VerificarSuspeitoFinal
void verificarSuspeitoFinal(PistaNode *bst, const char *acusado) {
    if (!bst) return;

    static int contador = 0;
    const char *suspeito = encontrarSuspeito(bst->pista);

    if (suspeito && strcmp(suspeito, acusado) == 0)
        contador++;

    verificarSuspeitoFinal(bst->esq, acusado);
    verificarSuspeitoFinal(bst->dir, acusado);

    if (bst->esq == NULL && bst->dir == NULL) {
        // apenas ao final da travessia total
        if (contador >= 2)
            printf("\nResultado: O suspeito %s É CULPADO!\n", acusado);
        else
            printf("\nResultado: O suspeito %s NÃO tem pistas suficientes.\n", acusado);
    }
}


//Main
int main() {

    // ------------------------------------------------------
    // Montando a mansão (árvore fixa)
    // ------------------------------------------------------
    Sala *hall = criarSala("Hall");
    hall->esq = criarSala("Biblioteca");
    hall->dir = criarSala("Cozinha");

    hall->esq->esq = criarSala("Escritorio");
    hall->esq->dir = criarSala("Porão");

    // ------------------------------------------------------
    // Criando tabela hash: pistas → suspeitos
    // ------------------------------------------------------
    inserirNaHash("Pegada de lama", "Jorge");
    inserirNaHash("Livro rasgado", "Maria");
    inserirNaHash("Faca faltando", "Jorge");
    inserirNaHash("Documento queimado", "Carlos");
    inserirNaHash("Luvas sujas de óleo", "Jorge");

    // ------------------------------------------------------
    // Explorar salas
    // ------------------------------------------------------
    printf("=== Detective Quest – Exploração da Mansão ===\n");

    PistaNode *colecaoPistas = NULL;
    explorarSalas(hall, &colecaoPistas);

    // ------------------------------------------------------
    // Exibir pistas coletadas
    // ------------------------------------------------------
    printf("\nPistas coletadas:\n");
    exibirPistas(colecaoPistas);

    // ------------------------------------------------------
    // Acusação final
    // ------------------------------------------------------
    char acusado[50];
    printf("\nDigite o nome do suspeito que deseja acusar: ");
    scanf(" %49[^\n]", acusado);

    printf("\nAnalisando pistas...\n");
    verificarSuspeitoFinal(colecaoPistas, acusado);

    return 0;
}
