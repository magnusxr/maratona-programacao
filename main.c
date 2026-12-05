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
#define PENALIDADE 5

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
    int tempo;                                  // Tempo de resolução em minutos
    bool resolvida;                             // True caso avaliação seja AC ou PE
};

// Struct para armazenar informações sobre uma equipe
struct Equipe {
    int resolvidas;
    int tempo_total;
    char nome_equipe[TAM_NOME_EQUIPE];
    char instituicao[TAM_INSTITUICAO];
    struct Integrante integrantes[MAX_INTEGRANTES];
    struct Questao questoes[NUM_QUESTOES];
};

/* Função para ler uma string e tirar o '\n' do final da string
   Como queremos ler uma string, não podemos usar scanf por ele lê até o primeiro whitespace e o trabalho exige nome completo com espaço.
   Então, usamos fgets que lê até o final da entrada incluindo o '\n', e usamos strcspn pra encontrar o índice do caractere indicado, no caso '\n', e substituí-lo por '\0' */
void lerStringTirarNovaLinha(char str[], int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Função para converter uma string para letras maiúsculas
void caixaAlta(char nome_origem[], char nome_alterado[]) {
    int i;
    int tam = strlen(nome_origem) + 1;                      // +1 para incluir o caractere nulo '\0'

    for (i = 0; i < tam; i++) {
        nome_alterado[i] = toupper(nome_origem[i]);         // Converte o caractere no índice i para maiúscula e armazena na string alterada
    }
}

// Algoritmo de busca pra validar se a equipe já existe
int buscaEquipe(struct Equipe equipes[], int qtd_equipes, char nome_buscado[]) {
    int i;
    char buscado_alta[TAM_NOME_EQUIPE];
    char atual_alta[TAM_NOME_EQUIPE];                       // Nome da equipe atual a ser comparada em maiúsculo

    caixaAlta(nome_buscado, buscado_alta);                  // Transforma nome buscado em caixa alta, mas não altera a string original

    for (i = 0; i < qtd_equipes; i++) {
        caixaAlta(equipes[i].nome_equipe, atual_alta);
        if (strcmp(atual_alta, buscado_alta) == 0) {        // Compara nome buscado em caixa alta com equipe do índice i
            return i;
        }
    }
    return -1;                                              // Retorna -1 caso não encontre a equipe
}

// Função pra validar o nome da equipe e checar se já existe
void validaNomeEquipe(struct Equipe equipes[], char nome_equipe[], int qtd_equipes) {
    while (1) {
        lerStringTirarNovaLinha(nome_equipe, TAM_NOME_EQUIPE);

        if (strlen(nome_equipe) > TAM_NOME_EQUIPE - 1) {
            printf("Nome da equipe deve ter até %d caracteres. Digite novamente: ", TAM_NOME_EQUIPE - 1);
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
    int i;
    int tam = strlen(nome);
    bool tem_espaco = false;                        // Assumimos que não tem espaço no nome inicialmente, ou seja, nome e sobrenome separados

    if (tam < 5 || tam > TAM_NOME - 1) {            // Verifica se o tamanho do nome está dentro do limite
        return false;
    }
    if (nome[0] == ' ' || nome[tam - 1] == ' ') {   // Verifica se o nome começa ou termina com espaço
        return false;                           
    }

    for (i = 0; i < tam; i++) {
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

// Função pra ler e validar o nome da instituição
void validaInstituicao(char instituicao[]) {
    while (1) {
        lerStringTirarNovaLinha(instituicao, TAM_INSTITUICAO);

        if (strlen(instituicao) == 0) {
            printf("Nome da instituicao nao pode ser vazio. Digite novamente: ");
            continue;
        }

        break; // Instituição válida
    }
}

// Função pra ler e validar os nomes dos integrantes
void lerNomePessoa(int numero, char nome[]) {
    while (1) {
        printf("Digite o nome do integrante %d: ", numero);
        lerStringTirarNovaLinha(nome, TAM_NOME);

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
    int i;
    
    while (1) {
        printf("Digite a questao (A-N): ");
        lerStringTirarNovaLinha(entrada, sizeof(entrada));

        if (strlen(entrada) == 1) {                         // Confere se tem somente 1 letra
            letra = toupper(entrada[0]);                    // Converte para maiúscula
            
            for (i = 0; i < NUM_QUESTOES; i++) {        // Procura a letra na lista
                if (letra == letras[i]) {
                    return i;
                }
            }
        }

        printf("Questao invalida. Digite uma unica letra de A ate N.\n");
    }
}

// Função pra ler o tempo em minutos da submissão até ser válido
int lerTempo() {
    char entrada[20];                           // 20 como folga pra não sobrar nada no buffer em casos de entradas erradas
    int tam, i;
    bool valido;

    while (1) {
        printf("Digite o tempo da submissao em minutos: ");
        lerStringTirarNovaLinha(entrada, sizeof(entrada));
        tam = strlen(entrada);

        valido = tam >= 1 && tam <= 4;          // Evita números grandes demais pra int

        for (i = 0; i < tam && valido; i++) {
            if (!isdigit(entrada[i])) {         // Confere caractere por caractere e para assim que encontra algo diferente de '0' a '9'
                valido = false;
            }
        }

        if (valido) {
            return strtol(entrada, NULL, 10);
        }

        printf("Tempo invalido. Digite apenas numeros de 0 a 9999.\n");
    }
}

// Função pra ler a avaliação do judge
bool lerAvaliacao() {
    char entrada[10];

    while (1) {
        printf("Digite a avaliacao (AC, PE, MLE, TLE, WA): ");
        lerStringTirarNovaLinha(entrada, sizeof(entrada));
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
        printf("Digite o nome da equipe ou aperte ENTER para cancelar: ");
        lerStringTirarNovaLinha(nome, sizeof(nome));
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

        equipes[e].resolvidas++;                                                              // Incrementa o número de questões resolvidas pela equipe
        equipes[e].tempo_total += sub.tempo + PENALIDADE * equipes[e].questoes[q].rejeicoes;  // Adiciona o tempo da submissão + penalidade por rejeições

        printf("Submissao aceita!\n\n");
    }
    else {
        equipes[e].questoes[q].rejeicoes++;
        printf("Submissao rejeitada.\n\n");
    }
}

// Função para comparar duas equipes para ordenação
bool vemAntesNoPlacar(struct Equipe equipes[], int eq_a, int eq_b) {
    if (equipes[eq_a].resolvidas > equipes[eq_b].resolvidas) {
        return true;
    }
    if (equipes[eq_a].resolvidas < equipes[eq_b].resolvidas) {
        return false;
    }

    // Se chegar aqui, resolveram a mesma quantidade e desempatam pelo tempo
    if (equipes[eq_a].tempo_total < equipes[eq_b].tempo_total) {
        return true;
    }

     return false;      // Tempo maior ou igual = não vem antes
}

// Função para retornar o símbolo da questão no placar
char statusQuestao(struct Questao questao) {
    if (questao.resolvida) {
        return 'A';      // Aceita
    }
    if (questao.rejeicoes > 0) {
        return 'X';      // Rejeitada
    }
    return '-';          // Não submetida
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
    opcao = strtol(temp, NULL, 10);                   // Converte a string para long
    return opcao;
}

/* Função para cadastrar uma equipe
   Passamos "int *qtd_equipes" como parâmetro com * porque, dessa forma, alteramos o valor da variável qtd_equipes da main. Se passássemos "int qtd_equipes" sem o *,
   estaríamos mudando o valor da variável somente dentro da função. Quando a função terminasse, a cópia da variável sumiria e a variável da main continuaria zerada.
   Então, quando incrementamos com "(*qtd_equipes)++", estamos alterando o valor da variável guardada no endereço de qtd_equipes.
   Se fosse "*(qtd_equipes)++", estaríamos alternando o endereço da memória ao invés do conteúdo.
   Dentro da função, "equipes[*qtd_equipes].X" lê o contador da main e usa como índice da próxima posição livre.
*/
void cadastroEquipe(struct Equipe equipes[], int *qtd_equipes) {
    int i;

    if (*qtd_equipes >= MAX_EQUIPES) {
        printf("Limite de equipes cadastradas atingido.\n\n");
        return;
    }

    printf("\n===== CADASTRO DE EQUIPE =====\n");

    printf("Digite o nome da equipe: ");
    validaNomeEquipe(equipes, equipes[*qtd_equipes].nome_equipe, *qtd_equipes);

    printf("Digite o nome da instituicao: ");
    validaInstituicao(equipes[*qtd_equipes].instituicao);
    
    for (i = 0; i < MAX_INTEGRANTES; i++) {       // Loop dedicado para cadastrar os integrantes
        lerNomePessoa(i + 1, equipes[*qtd_equipes].integrantes[i].nome);
    }

    (*qtd_equipes)++;                                 // Incrementa o contador de equipes cadastradas
    printf("\nEquipe cadastrada com sucesso!\n\n");
}

// Função para buscar equipes por instituição
void buscaInstituicao(struct Equipe equipes[], int qtd_equipes) {
    char busca[TAM_INSTITUICAO];
    char busca_alta[TAM_INSTITUICAO];
    char atual_alta[TAM_INSTITUICAO];
    char nome_j[TAM_NOME_EQUIPE];
    char nome_menor[TAM_NOME_EQUIPE];
    int indices[MAX_EQUIPES];
    int encontradas = 0;
    int i, j, menor, aux;

    printf("\n===== BUSCA POR INSTITUICAO =====\n");

    if (qtd_equipes == 0) {
        printf("Nenhuma equipe cadastrada.\n\n");
        return;
    }

    printf("Digite o nome da instituicao: ");
    lerStringTirarNovaLinha(busca, TAM_INSTITUICAO);
    caixaAlta(busca, busca_alta);

    /* Coloca todas as instituições em letra maiúscula pra agrupar todas as equipes (unirio = UNIRIO = Unirio)
      A cada volta que o loop faz, a instituição da equipe i é copiada em letra maiúscula e comparada com a instituição buscada (por exemplo, UNIRIO). */
    for (i = 0; i < qtd_equipes; i++) {
        caixaAlta(equipes[i].instituicao, atual_alta);

        /* Quando a comparação dá igual, o índice i é guardado na posição 'encontradas' do array indices.
          Por exemplo, o resultado poderia dar 'indices = [0, 2, 3], indicando que as equipes dos índices 0, 2 e 3 são da mesma instituição. */
        if (strcmp(atual_alta, busca_alta) == 0) {
            indices[encontradas] = i;
            encontradas++;
        }
    }

    // Caso 'encontradas' não seja incrementada no loop anterior, indica que a instituição buscada não existe
    if (encontradas == 0) {
        printf("Instituicao nao encontrada.\n\n");
        return;
    }

    // Selection sort pra ordenar os índices pelo nome das equipes em ordem alfabética.
    // Pra cada posição i, procuramos entre as equipes que sobraram de uma mesma instituição pela de menor nome pra trazê-la pra posição i
    for (i = 0; i < encontradas - 1; i++) {
        menor = i;

        // Loop interno compara as posições seguintes (i + 1) com a menor atual.
        for (j = i + 1; j < encontradas; j++) {
            caixaAlta(equipes[indices[j]].nome_equipe, nome_j);
            caixaAlta(equipes[indices[menor]].nome_equipe, nome_menor);
            if (strcmp(nome_j, nome_menor) < 0) {
                menor = j;
            }
        }

        // Quando 'menor' =! i, trocamos as posições e, finalmente, colocamos a "menor" letra em primeiro seguindo ASCII.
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
        return;
    }

    sub.equipe = lerEquipe(equipes, qtd_equipes);
    if (sub.equipe == -1) {
        printf("Registro cancelado.\n\n");
        return;
    }

    sub.questao = lerQuestao();
    sub.tempo = lerTempo();
    sub.aceito = lerAvaliacao();

    atualizarDesempenho(equipes, sub);
}

void mostrarPlacar(struct Equipe equipes[], int qtd_equipes) {
    int indices[MAX_EQUIPES];
    int i, j, k, melhor, aux, posicao, eq;
    char letras[] = "ABCDEFGHIJKLMN";

    printf("\n===== PLACAR =====\n");

    if (qtd_equipes == 0) {
        printf("Nenhuma equipe cadastrada.\n\n");
        return;
    }

    // Monta o array de índices com todas as equipes
    for (i = 0; i < qtd_equipes; i++) {
        indices[i] = i;
    }

    // Ordena os índices por colocação com selection sort
    for (i = 0; i < qtd_equipes - 1; i++) {
        melhor = i;

        for (j = i + 1; j < qtd_equipes; j++) {
            if (vemAntesNoPlacar(equipes, indices[j], indices[melhor])) {
                melhor = j;
            }
        }

        if (melhor != i) {
            aux = indices[i];
            indices[i] = indices[melhor];
            indices[melhor] = aux;
        }
    }

    // Imprime o cabeçalho do placar
    printf("%-4s %-50s ", "Pos", "Equipe");
    for (k = 0; k < NUM_QUESTOES; k++) {
        printf("%c ", letras[k]);
    }
    printf("%4s %6s\n", "Res", "Tempo");

    for (k = 0; k < 99; k++) {
        printf("-");
    }
    printf("\n");

    // Imprime uma linha por equipe na ordem de classificação
    posicao = 1;
    for (i = 0; i < qtd_equipes; i++) {
        eq = indices[i];

        if (i > 0 && !vemAntesNoPlacar(equipes, indices[i - 1], eq)) {
            // Posição continua a mesma
        }
        else {
            posicao = i + 1;
        }

        printf("%-4d %-50s ", posicao, equipes[eq].nome_equipe);
        for (k = 0; k < NUM_QUESTOES; k++) {
            printf("%c ", statusQuestao(equipes[eq].questoes[k]));
        }
        printf("%4d %6d\n", equipes[eq].resolvidas, equipes[eq].tempo_total);
    }

    printf("\n");
}

int main() {
    int qtd_equipes = 0;                              // Contador de equipes cadastradas
    static struct Equipe equipes[MAX_EQUIPES];        // Array para armazenar as equipes cadastradas, todas as informações começam zeradas por conta do 'static'

    while (1) {
        int opcao = Menu();                           // Exibe o menu e obtém a opção escolhida pelo usuário
        switch (opcao) {
            case 1:                                   // Chama a função de cadastro de equipe
                cadastroEquipe(equipes, &qtd_equipes);
                break;
            case 2:                                   // Chama a função de busca por instituição
                buscaInstituicao(equipes, qtd_equipes); 
                break;
            case 3:                                   // Chama a função de registro de submissão
                registroSubmissao(equipes, qtd_equipes);
                break;
            case 4:                                   // Chama a função de apresentação de placar
                mostrarPlacar(equipes, qtd_equipes);
                break;
            case 5:
                printf("Saindo do programa...\n");
                return 0;                              // Encerra o programa
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    }
}
