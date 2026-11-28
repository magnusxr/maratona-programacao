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
   Como queremos ler uma string, não podemos usar scanf por ele ler até o primeiro whitespace e o trabalho exige nome completo. Então, usamos fgets que lê até o final da entrada incluindo o '\n', e usamos strcspn pra encontrar o índice do caractere indicado, no caso '\n', e substituí-lo por '\0' */
void leituraNome(char nome[], int tamanho) {
    fgets(nome, tamanho, stdin);
    nome[strcspn(nome, "\n")] = '\0';
}

/* Função para exibir o menu e retornar a opção escolhida pelo usuário
   Usamos scanf na primeira iteração, mas quando dávamos enter pra escolher a opção do menu, o enter('\n') ficava no buffer e automaticamente pulava a parte de digitar o nome da equipe na hora de cadastrar.
   Pra remediar isso, optamos pelo fgets. Usamos uma variável temporária pra armazenar a entrada como string com espaço suficiente só pra ter certeza que não daria overflow, e usamos sizeof(temp) pra ter o tamanho exato da string + \n. Depois, usamos strtol pra converter pra inteiro.
   A escolha de usar strtol ao invés de atoi (que é o que foi mostrado no slide da disciplina e é "mais simples") se dá pela necessidade de validação das entradas. atoi causa comportamento indefinido no caso de overflow. Se o usuário digitar uma letra ou 0, por exemplo, atoi retorna 0, então não conseguimos diferenciar o que o usuário digitou.
*/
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
    opcao = strtol(temp, NULL, 10);                   // Converte a opção para long
    return opcao;
}

/* Função para cadastrar uma equipe
   Passamos "int *qtd_equipes" como parâmetro com * porque, dessa forma, alteramos o valor da variável qtd_equipes da main. Se passássemos "int qtd_equipes" sem o *, estaríamos mudando o valor da variável somente dentro da função. Quando a função terminasse, a cópia da variável sumiria e a variável da main continuaria zerada.
   Então, quando incrementamos com "(*qtd_equipes)++", estamos alterando o valor da variável guardada no endereço de qtd_equipes. Se fosse "*(qtd_equipes)++", estaríamos alternando o endereço da memória ao invés do conteúdo.
   Dentro da função, "equipes[*qtd_equipes].X" altera o conteúdo do endereço qtd_equipes no próximo índice livre.
*/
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
// TODO: ordenação por ordem alfabética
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
