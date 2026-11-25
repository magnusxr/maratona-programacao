#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#define MAX_EQUIPES 5001
#define MAX_INTEGRANTES 3
#define TAM_NOME 101
#define TAM_NOME_EQUIPE 51
#define TAM_INSTITUICAO 51
#define NUM_QUESTOES 14

// Struct para armazenar informações sobre um integrante da equipe
struct Integrante {
    char nome[TAM_NOME];
};

// Struct para armazenar informações sobre o desempenho de uma equipe
struct Desempenho {
    char questoes[NUM_QUESTOES];                      // 14 questões, de A a N
    int tempo[NUM_QUESTOES];                          // Tempo em minutos para cada questão
    bool questoes_resolvidas[NUM_QUESTOES];           // Indica se a questão foi resolvida (true) ou não (false)
};

// Struct para armazenar informações sobre uma submissão
struct Submissao {
    char nome_equipe[TAM_NOME_EQUIPE];
    char questao_resolvida;
    int tempo_submissao;                              // Tempo em minutos da submissão
    char resultado_submissao;                         // AC ou PE = ACEITO; MLE, TLE, WA = REJEITADO
};

// Struct para armazenar informações sobre uma equipe
struct Equipe {
    char nome_equipe[TAM_NOME_EQUIPE];
    char instituicao[TAM_INSTITUICAO];
    struct Integrante integrantes[MAX_INTEGRANTES];
    struct Desempenho desempenho;
};

/* Função para ler o nome e tirar o '\n' do final da string
   strcspn: encontra a posição do caractere indicado, no caso '\n', substitui por '\0' */
void leituraNome(char nome[], int tamanho) {
    fgets(nome, tamanho, stdin);
    nome[strcspn(nome, "\n")] = '\0';
}

// Função para exibir o menu e retornar a opção escolhida pelo usuário
int Menu() {
    char temp[10];
    int opcao;
    printf("===== MENU =====\n");                     // Cada número representa uma opção do menu
    printf("1. Cadastro de equipe\n");
    printf("2. Busca por instituicao\n");
    printf("3. Registro de submissao\n");
    printf("4. Apresentacao do placar\n");
    printf("5. Sair\n");                              // Caso escolha 5, o programa será encerrado
    printf("Escolha uma opcao: ");
    fgets(temp, sizeof(temp), stdin);                 // Lê a opção escolhida pelo usuário
    opcao = strtol(temp, NULL, 10);                   // Converte a opção para inteiro
    return opcao;
}

// Função para cadastrar uma equipe
void cadastroEquipe(struct Equipe equipes[], int *qtd_equipes) {
    printf("\n===== CADASTRO DE EQUIPE =====\n");
    printf("Digite o nome da equipe: ");
    leituraNome(equipes[*qtd_equipes].nome_equipe, sizeof(equipes[*qtd_equipes].nome_equipe));
    printf("Digite o nome da instituicao: ");
    leituraNome(equipes[*qtd_equipes].instituicao, sizeof(equipes[*qtd_equipes].instituicao));
    printf("Digite o nome do integrante 1: ");
    leituraNome(equipes[*qtd_equipes].integrantes[0].nome, sizeof(equipes[*qtd_equipes].integrantes[0].nome));
    printf("Digite o nome do integrante 2: ");
    leituraNome(equipes[*qtd_equipes].integrantes[1].nome, sizeof(equipes[*qtd_equipes].integrantes[1].nome));
    printf("Digite o nome do integrante 3: ");
    leituraNome(equipes[*qtd_equipes].integrantes[2].nome, sizeof(equipes[*qtd_equipes].integrantes[2].nome));

    (*qtd_equipes)++;                                 // Incrementa o contador de equipes cadastradas
}

// Função para buscar equipes por instituição
void buscaInstituicao(struct Equipe equipes[], int qtd_equipes) {
    printf("\n===== BUSCA POR INSTITUICAO =====\n");
    if (qtd_equipes == 0) {
        printf("Nenhuma equipe cadastrada.\n");
        printf("\n");
    }
    else {
        printf("Digite o nome da instituicao: ");
        leituraNome(equipes[qtd_equipes].instituicao, sizeof(equipes[qtd_equipes].instituicao));

        for (int i = 0; i < qtd_equipes; i++) {
            if (strcmp(equipes[i].instituicao, equipes[qtd_equipes].instituicao) == 0) {
                printf("Equipes de %s:\n", equipes[i].instituicao);
                printf("  - %s\n", equipes[i].nome_equipe);
                printf("    Integrantes: %s, %s, %s\n", equipes[i].integrantes[0].nome, equipes[i].integrantes[1].nome, equipes[i].integrantes[2].nome);
                printf("\n");
            }
        }
    }
};

int main() {
    int qtd_equipes = 0;                              // Contador de equipes cadastradas
    static struct Equipe equipes[MAX_EQUIPES];        // Array para armazenar as equipes cadastradas

    while (1) {
        int opcao = Menu();                           // Exibe o menu e obtém a opção escolhida pelo usuário
        switch (opcao) {
            case 1:                                   // Chama a função de cadastro de equipe
                cadastroEquipe(equipes, &qtd_equipes);
                printf("\nEquipe cadastrada com sucesso!\n\n");
                break;
            case 2:                                   // Chama a função de busca por instituição
                buscaInstituicao(equipes, qtd_equipes); 
                break;
            case 3:
                printf("Ainda nao implementado.\n");
                break;
            case 4:
                printf("Ainda nao implementado.\n");
                break;
            case 5:
                printf("Saindo do programa...\n");
                return 0;                              // Encerra o programa
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    }
}