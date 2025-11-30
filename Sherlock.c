#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 26

// ------------------------------------------------------------
// ESTRUTURA NIVEL NOVATO - ARVORE BINARIA DE SALAS
// ------------------------------------------------------------

// struct que representa uma sala da mansao
typedef struct sala {
    char nome[50];
    struct sala *esq;
    struct sala *dir;
} Sala;

// cria uma nova sala
Sala* criarSala(char nome[]) {
    Sala *nova = (Sala*) malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    nova->esq = NULL;
    nova->dir = NULL;
    return nova;
}

// ------------------------------------------------------------
// ESTRUTURA NIVEL AVENTUREIRO - ARVORE DE BUSCA DE PISTAS
// ------------------------------------------------------------

// no da BST de pistas
typedef struct pista {
    char texto[50];
    struct pista *esq;
    struct pista *dir;
} Pista;

// cria no de pista
Pista* criarPista(char texto[]) {
    Pista *nova = (Pista*) malloc(sizeof(Pista));
    strcpy(nova->texto, texto);
    nova->esq = NULL;
    nova->dir = NULL;
    return nova;
}

// verifica se pista ja existe (necessario para evitar duplicacao)
int existePista(Pista *raiz, char texto[]) {
    if (raiz == NULL) return 0;

    int cmp = strcmp(texto, raiz->texto);

    if (cmp == 0) return 1;                 // encontrada
    else if (cmp < 0) return existePista(raiz->esq, texto);
    else return existePista(raiz->dir, texto);
}

// insere pista na BST evitando repeticao
Pista* inserirPista(Pista *raiz, char texto[]) {

    // evita inserir pista duplicada
    if (existePista(raiz, texto))
        return raiz;

    if (raiz == NULL)
        return criarPista(texto);

    if (strcmp(texto, raiz->texto) < 0)
        raiz->esq = inserirPista(raiz->esq, texto);
    else
        raiz->dir = inserirPista(raiz->dir, texto);

    return raiz;
}

// lista pistas em ordem alfabetica
void listarPistas(Pista *raiz) {
    if (raiz == NULL) return;
    listarPistas(raiz->esq);
    printf(" - %s\n", raiz->texto);
    listarPistas(raiz->dir);
}

// ------------------------------------------------------------
// ESTRUTURA NIVEL MESTRE - TABELA HASH DE SUSPEITOS
// ------------------------------------------------------------

// item da tabela hash
typedef struct suspeito {
    char nome[50];
    char pista[50];
    int contador;
    struct suspeito *prox;
} Suspeito;

// tabela hash
Suspeito* tabela[TAM_HASH];

// inicializa tabela hash
void inicializarHash() {
    for (int i = 0; i < TAM_HASH; i++)
        tabela[i] = NULL;
}

// funcao hash simples
int hash(char nome[]) {
    char c = nome[0];
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= 'A' && c <= 'Z') return c - 'A';
    return 0;
}

// insere relacao pista -> suspeito com protecao anti-duplicacao
void inserirHash(char pista[], char nome[]) {
    int indice = hash(nome);
    Suspeito *aux = tabela[indice];

    // verifica se a associacao ja existe
    while (aux != NULL) {
        if (strcmp(aux->pista, pista) == 0 &&
            strcmp(aux->nome, nome) == 0) {
            aux->contador++;   // apenas incrementa
            return;
        }
        aux = aux->prox;
    }

    // se nao existe, cria nova
    Suspeito *novo = (Suspeito*) malloc(sizeof(Suspeito));
    strcpy(novo->nome, nome);
    strcpy(novo->pista, pista);
    novo->contador = 1;
    novo->prox = tabela[indice];
    tabela[indice] = novo;
}

// lista todas as associacoes
void listarAssociacoes() {
    int vazio = 1;

    printf("\nAssociacoes pista -> suspeito:\n");

    for (int i = 0; i < TAM_HASH; i++) {
        Suspeito *aux = tabela[i];

        while (aux != NULL) {
            vazio = 0;
            printf("Pista: %s  ->  Suspeito: %s\n",
                aux->pista, aux->nome);
            aux = aux->prox;
        }
    }

    if (vazio)
        printf("Nenhum suspeito encontrado ate o momento.\n");
}

// encontra o suspeito com maior contador
char* suspeitoMaisProvavel() {
    char *nome = "";
    int maior = 0;

    for (int i = 0; i < TAM_HASH; i++) {
        Suspeito *aux = tabela[i];

        while (aux != NULL) {
            if (aux->contador > maior) {
                maior = aux->contador;
                nome = aux->nome;
            }
            aux = aux->prox;
        }
    }

    return nome;
}

// ------------------------------------------------------------
// SISTEMA DE EXPLORACAO DA MANSAO
// ------------------------------------------------------------

void explorarSalas(Sala *atual, Pista **arvorePistas) {
    char op;

    while (atual != NULL) {

        printf("\nVoce esta na sala: %s\n", atual->nome);

        // adiciona pistas somente uma vez por sala
        if (strcmp(atual->nome, "Biblioteca") == 0) {
            if (!existePista(*arvorePistas, "pagina rasgada")) {
                *arvorePistas = inserirPista(*arvorePistas, "pagina rasgada");
                inserirHash("pagina rasgada", "Charles");
            }
        }

        if (strcmp(atual->nome, "Cozinha") == 0) {
            if (!existePista(*arvorePistas, "faca suja")) {
                *arvorePistas = inserirPista(*arvorePistas, "faca suja");
                inserirHash("faca suja", "Marina");
            }
        }

        if (strcmp(atual->nome, "Sotao") == 0) {
            if (!existePista(*arvorePistas, "luva queimada")) {
                *arvorePistas = inserirPista(*arvorePistas, "luva queimada");
                inserirHash("luva queimada", "Charles");
            }
        }

        // menu de navegacao
        printf("\nEscolha uma acao:\n");
        printf(" e - ir para esquerda\n");
        printf(" d - ir para direita\n");
        printf(" p - listar pistas\n");
        printf(" o - listar associacoes\n");
        printf(" s - sair da exploracao\n");
        scanf(" %c", &op);

        if (op == 'e') {
            if (atual->esq == NULL)
                printf("Nao existe sala a esquerda.\n");
            else
                atual = atual->esq;
        }

        else if (op == 'd') {
            if (atual->dir == NULL)
                printf("Nao existe sala a direita.\n");
            else
                atual = atual->dir;
        }

        else if (op == 'p') {
            if (*arvorePistas == NULL)
                printf("Nenhuma pista encontrada ainda.\n");
            else
                listarPistas(*arvorePistas);
        }

        else if (op == 'o') {
            listarAssociacoes();
        }

        else if (op == 's') {
            break;
        }

        else {
            printf("Opcao invalida.\n");
        }
    }
}

// ------------------------------------------------------------
// MAIN
// ------------------------------------------------------------

int main() {

    // cria salas
    Sala *hall = criarSala("Hall de Entrada");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *cozinha = criarSala("Cozinha");
    Sala *salaJantar = criarSala("Sala de Jantar");
    Sala *sotao = criarSala("Sotao");

    // conecta salas
    hall->esq = biblioteca;
    hall->dir = cozinha;
    biblioteca->esq = sotao;
    biblioteca->dir = salaJantar;

    // inicializa estruturas
    Pista *arvorePistas = NULL;
    inicializarHash();

    // inicia navegacao
    explorarSalas(hall, &arvorePistas);

    // determina suspeito final
    char *suspeito = suspeitoMaisProvavel();

    if (strcmp(suspeito, "") == 0)
        printf("\nNenhum suspeito encontrado.\n");
    else
        printf("\nSuspeito mais provavel: %s\n", suspeito);

    return 0;
}
