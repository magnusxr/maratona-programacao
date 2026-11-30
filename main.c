#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX_EQUIPES 5000
#define MAX_INTEGRANTES 3
#define TAM_NOME 101
#define TAM_NOME_EQUIPE 51
#define TAM_INSTITUICAO 51
#define NUM_QUESTOES 14

// Struct para armazenar informações sobre um integrante da equipe
struct Integrante {
    char nome[TAM_NOME];
};

// Struct para agrupar informações sobre uma submissão
struct Submissao {
    int equipe;                                 // Guarda o índice da equipe no array de equipes
    int questao;                                // Guarda o índice da questão a ser submetida
    int tempo;                                  // Tempo em minutos da submissão
    bool aceito;                                // AC ou PE = ACEITO; MLE, TLE, WA = REJEITADO
};

// Struct para agrupar informações sobre uma questão
struct Questao {
    int rejeicoes;                              // Submissões rejeitadas
    bool resolvida;                             // True caso avaliação seja AC ou PE
    int tempo;                                  // Tempo de resolução em minutos
};

// Struct para armazenar informações sobre uma equipe
struct Equipe {
    char nome_equipe[TAM_NOME_EQUIPE];
    char instituicao[TAM_INSTITUICAO];
    struct Integrante integrantes[MAX_INTEGRANTES];
    struct Questao questoes[NUM_QUESTOES];
};

/* Função para ler o nome e tirar o '\n' do final da string
   Como queremos ler uma string, não podemos usar scanf por ele ler até o primeiro whitespace e o trabalho exige nome completo.
   Então, usamos fgets que lê até o final da entrada incluindo o '\n', e usamos strcspn pra encontrar o índice do caractere indicado, no caso '\n', e substituí-lo por '\0' */
void tirarNewLine(char nome[], int tamanho) {
    fgets(nome, tamanho, stdin);
    nome[strcspn(nome, "\n")] = '\0';
}

// Função para converter uma string para letras maiúsculas
void caixaAlta(char nome_origem[], char nome_alterado[]) {
    int tam = strlen(nome_origem) + 1;  // +1 para incluir o caractere nulo '\0'

    for (int i = 0; i < tam; i++) {
        nome_alterado[i] = toupper(nome_origem[i]);
    }
}

/* Algoritmo de busca pra validar se a equipe já existe
   Busca no array de equipes pegando o valor de qtd_equipes e o nome da equipe que o usuário digitou. Colocamos tudo em maiúsculo para igualar em situações de maiúsculas e minúsculas. Caso a comparação seja igual a 0, significa que a equipe já existe. Caso contrário, retorna -1, ou seja, não existe. */
int buscaEquipe(struct Equipe equipes[], int qtd_equipes, char nome_buscado[]) {
    char buscado_alta[TAM_NOME_EQUIPE];
    char atual_alta[TAM_NOME_EQUIPE];

    caixaAlta(nome_buscado, buscado_alta);

    for (int i = 0; i < qtd_equipes; i++) {
        caixaAlta(equipes[i].nome_equipe, atual_alta);
        if (strcmp(atual_alta, buscado_alta) == 0) {
            return i;
        }
    }
    return -1;
}

// Função pra validar o nome da equipe e checar se já existe
void validaNomeEquipe(struct Equipe equipes[], char nome_equipe[], int qtd_equipes) {
    while (1) {
        tirarNewLine(nome_equipe, TAM_NOME_EQUIPE);

        if (strlen(nome_equipe) < 3 || strlen(nome_equipe) > TAM_NOME_EQUIPE - 1) {
            printf("Nome da equipe deve ter entre 3 e %d caracteres. Digite novamente: ", TAM_NOME_EQUIPE - 1);
            continue;
        }
        if (buscaEquipe(equipes, qtd_equipes, nome_equipe) != -1) {
            printf("Equipe ja cadastrada. Digite outro nome: ");
            continue;
        }

        break; // Nome válido e único
    }
}

// Função pra validar o nome dos integrantes
bool validaNomePessoa(char nome[]) {
    int tam = strlen(nome);
    bool tem_espaco = false;                        // Assumimos que não tem espaço no nome inicialmente, ou seja, nome e sobrenome separados

    if (tam < 5 || tam > TAM_NOME - 1) {            // Verifica se o tamanho do nome está dentro do limite
        return false;
    }
    if (nome[0] == ' ' || nome[tam - 1] == ' ') {   // Verifica se o nome começa ou termina com espaço
        return false;                           
    }

    for (int i = 0; i < tam; i++) {
        char c = nome[i];
        if (c == ' ') {
            tem_espaco = true;
        }
        else if (!isalpha(c) && c != '-' && c != '\'') {  // Verifica se o caractere não é uma letra, hífen ou apóstrofo
            return false;
        }
    }

    return tem_espaco;
}

// Função pra ler e validar os nomes dos integrantes
void lerNomePessoa(int numero, char nome[]) {
    while (1) {
        printf("Digite o nome do integrante %d: ", numero);
        tirarNewLine(nome, TAM_NOME);

        if (validaNomePessoa(nome)) {
            return;
        }

        else {
            printf("Nome invalido. Insira nome e sobrenome (de 5 a %d caracteres)\n", TAM_NOME - 1);
            printf("contendo apenas letras, espacos, hifens e apostrofos.\n");
        }
    }
}

// Função pra ler a letra da questão até ser válida e retorna seu índice
int lerQuestao() {
    char letras[] = "ABCDEFGHIJKLMN";       // Questões válidas na ordem correta
    char entrada[10];
    char letra;
    
    while (1) {
        printf("Digite a questao (A-N): ");
        tirarNewLine(entrada, sizeof(entrada));

        if (strlen(entrada) == 1) {                         // Confere se tem somente 1 letra
            letra = toupper(entrada[0]);                    // Converte para maiúscula
            
            for (int i = 0; i < NUM_QUESTOES; i++) {        // Procura a letra na lista
                if (letra == letras[i]) {
                    return i;
                }
            }
        }

        else {
            printf("Questao invalida. Digite uma unica letra de A ate N.\n");
        }
    }
}

// Função pra ler o tempo em minutos da submissão até ser válido
int lerTempo() {
    char entrada[20];                           // 20 como folga pra não sobrar nada no buffer em casos de entradas erradas
    int tam;
    bool valido;

    while (1) {
        printf("Digite o tempo da submissao em minutos: ");
        tirarNewLine(entrada, sizeof(entrada));
        tam = strlen(entrada);

        valido = tam >= 1 && tam <= 5;          // Evita números grandes demais pra int

        for (int i = 0; i < tam && valido; i++) {
            if (!isdigit(entrada[i])) {         // Confere caractere por caractere e para assim que encontra algo diferente de '0' a '9'
                valido = false;
            }
        }

        if (valido) {
            return strtol(entrada, NULL, 10);
        }

        printf("Tempo invalido. Digite apenas numeros de 0 a 99999.\n");
    }
}

// Função pra ler a avaliação do judge
bool lerAvaliacao() {
    char entrada[10];

    while (1) {
        printf("Digite a avaliacao (AC, PE, MLE, TLE, WA): ");
        tirarNewLine(entrada, sizeof(entrada));
        caixaAlta(entrada, entrada);

        if (strcmp(entrada, "AC") == 0 || strcmp(entrada, "PE") == 0) {
            return true;        // Submissão aceita
        }
        if (strcmp(entrada, "MLE") == 0 || strcmp(entrada, "TLE") == 0 || strcmp(entrada, "WA") == 0) {
            return false;       // Submissão rejeitada
        }

        printf("Avaliacao invalida.\n");
    }
}

// Função pra ler o nome de uma equipe
int lerEquipe(struct Equipe equipes[], int qtd_equipes) {
    char nome[TAM_NOME_EQUIPE];
    int indice;

    while (1) {
        printf("Digite o nome da equipe: ");
        tirarNewLine(nome, sizeof(nome));
        indice = buscaEquipe(equipes, qtd_equipes, nome);

        if (strlen(nome) == 0) {
            return -1;                  // Usado na função de registro pra voltar pro menu
        }

        if (indice != -1) {
            return indice;              // Equipe encontrada
        }

        else {
            printf("Equipe nao encontrada.\n");
        }
    }
}

// Função pra atualizar desempenho de uma equipe
void atualizarDesempenho(struct Equipe equipes[], struct Submissao sub) {
    int e = sub.equipe;             // Encurtar por conveniência
    int q = sub.questao;

    if (equipes[e].questoes[q].resolvida) {
        printf("Questao ja resolvida pela equipe. Submissao ignorada.\n\n");
        return;
    }
    if (sub.aceito) {
        equipes[e].questoes[q].resolvida = true;
        equipes[e].questoes[q].tempo = sub.tempo;
        printf("Submissao aceita!\n\n");
    }
    else {
        equipes[e].questoes[q].rejeicoes++;
        printf("Submissao rejeitada.\n\n");
    }
}

/* Função para exibir o menu e retornar a opção escolhida pelo usuário
   Usamos scanf na primeira iteração, mas quando dávamos enter pra escolher a opção do menu, o enter('\n') ficava no buffer e automaticamente pulava a parte de digitar o nome da equipe na hora de cadastrar.
   Pra remediar isso, optamos pelo fgets. Usamos uma variável temporária pra armazenar a entrada como string com espaço suficiente só pra ter certeza que não daria overflow,
   e usamos sizeof(temp) pra ter o tamanho exato da string + \n. Depois, usamos strtol pra converter pra inteiro.
   A escolha de usar strtol ao invés de atoi (que é o que foi mostrado no slide da disciplina e é "mais simples") se dá pela necessidade de validação das entradas.
   atoi causa comportamento indefinido no caso de overflow. Se o usuário digitar uma letra ou 0, por exemplo, atoi retorna 0, então não conseguimos diferenciar o que o usuário digitou.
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
   Passamos "int *qtd_equipes" como parâmetro com * porque, dessa forma, alteramos o valor da variável qtd_equipes da main. Se passássemos "int qtd_equipes" sem o *,
   estaríamos mudando o valor da variável somente dentro da função. Quando a função terminasse, a cópia da variável sumiria e a variável da main continuaria zerada.
   Então, quando incrementamos com "(*qtd_equipes)++", estamos alterando o valor da variável guardada no endereço de qtd_equipes.
   Se fosse "*(qtd_equipes)++", estaríamos alternando o endereço da memória ao invés do conteúdo.
   Dentro da função, "equipes[*qtd_equipes].X" altera o conteúdo do endereço qtd_equipes no próximo índice livre.
*/
void cadastroEquipe(struct Equipe equipes[], int *qtd_equipes) {
    printf("\n===== CADASTRO DE EQUIPE =====\n");

    printf("Digite o nome da equipe: ");
    validaNomeEquipe(equipes, equipes[*qtd_equipes].nome_equipe, *qtd_equipes);

    printf("Digite o nome da instituicao: ");
    tirarNewLine(equipes[*qtd_equipes].instituicao, sizeof(equipes[*qtd_equipes].instituicao));
    
    for (int i = 0; i < MAX_INTEGRANTES; i++) {       // Loop dedicado para cadastrar os integrantes
        lerNomePessoa(i + 1, equipes[*qtd_equipes].integrantes[i].nome);
    }

    (*qtd_equipes)++;                                 // Incrementa o contador de equipes cadastradas
}

// Função para buscar equipes por instituição
void buscaInstituicao(struct Equipe equipes[], int qtd_equipes) {
    char busca[TAM_INSTITUICAO];
    char busca_alta[TAM_INSTITUICAO];
    char atual_alta[TAM_INSTITUICAO];
    char nome_j[TAM_NOME_EQUIPE];
    char nome_menor[TAM_NOME_EQUIPE];
    int indices[TAM_NOME_EQUIPE];
    int encontradas = 0;
    int i, j, menor, aux;

    printf("\n===== BUSCA POR INSTITUICAO =====\n");

    if (qtd_equipes == 0) {
        printf("Nenhuma equipe cadastrada.\n\n");
    }

    printf("Digite o nome da instituicao: ");
    tirarNewLine(busca, TAM_INSTITUICAO);
    caixaAlta(busca, busca_alta);

    /* Coloca todas as instituições em letra maiúscula pra agrupar todas as equipes (unirio = UNIRIO = Unirio)
      A cada volta que o loop faz, a instituição da equipe i é copiada em letra maiúscula e comparada com a instituição buscada (por exemplo, UNIRIO). */
    for (i = 0; i < qtd_equipes; i++) {
        caixaAlta(equipes[i].instituicao, atual_alta);

        /* Quando a comparação dá igual, o índice i é guardado na posição 'encontradas' do array indices.
          Por exemplo, o resultado poderia dar 'indices = [0, 2, 3], indicando que as equipes dos índices 0, 2 e 3 são da mesma equipe. */
        if (strcmp(atual_alta, busca_alta) == 0) {
            indices[encontradas] = i;
            encontradas++;
        }
    }

    /* Caso 'encontradas' não seja incrementada no loop anterior, ou seja, a comparação não deu igual em momento algum,
       indica que a instituição buscada não existe. */
    if (encontradas == 0) {
        printf("Instituicao nao encontrada.\n\n");
        return;
    }

    /* Selection sort pra ordenar os índices pelo nome das equipes em ordem alfabética.
       Pra cada posição i, procuramos entre as equipes que sobraram de uma mesma instituição pela de menor nome pra trazê-la pra posição i. */
    for (i = 0; i < encontradas - 1; i++) {
        menor = i;

        /* Loop interno compara as posições seguintes (i + 1) com a menor atual. */
        for (j = i + 1; j < encontradas; j++) {
            caixaAlta(equipes[indices[j]].nome_equipe, nome_j);
            caixaAlta(equipes[indices[menor]].nome_equipe, nome_menor);
            if (strcmp(nome_j, nome_menor) < 0) {
                menor = j;
            }
        }

        /* Quando 'menor' =! i (0), trocamos as posições e, finalmente, colocamos a "menor" letra em primeiro seguindo ASCII. */
        if (menor != i) {
            aux = indices[i];
            indices[i] = indices[menor];
            indices[menor] = aux;
        }
    }

    // Imprimir equipes em ordem alfabética + nomes dos integrantes
    printf("\nEquipes de %s:\n", busca);
    for (i = 0; i < encontradas; i++) {
        struct Equipe e = equipes[indices[i]];
        printf("  - %s\n", e.nome_equipe);
        printf("    Integrantes: %s, %s, %s\n", e.integrantes[0].nome, e.integrantes[1].nome, e.integrantes[2].nome);
    }

    printf("\n");
}

// Função para registrar uma submissão
void registroSubmissao(struct Equipe equipes[], int qtd_equipes) {
    struct Submissao sub;

    printf("\n===== REGISTRO DE SUBMISSAO =====\n");

    if (qtd_equipes == 0) {
        printf("Nenhuma equipe cadastrada.\n\n");
    }

    sub.equipe = lerEquipe(equipes, qtd_equipes);
    if (sub.equipe == -1) {
        return;
    }

    sub.questao = lerQuestao();
    sub.tempo = lerTempo();
    sub.aceito = lerAvaliacao();

    atualizarDesempenho(equipes, sub);
}

int main() {
    int qtd_equipes = 0;                              // Contador de equipes cadastradas
    static struct Equipe equipes[MAX_EQUIPES];        // Array para armazenar as equipes cadastradas, todas as informações começam zeradas por conta do 'static'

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
            case 3:                                   // Chama a função de registro de submissão
                registroSubmissao(equipes, qtd_equipes);
                break;
            case 4:                                   // Chama a função de apresentação de placar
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
