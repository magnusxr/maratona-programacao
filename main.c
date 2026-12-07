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
    int resolvidas;                                     // Número de questões resolvidas
    int tempo_total;                                    // Tempo total em minutos da equipe (tempo de resolução + penalidades)
    char nome_equipe[TAM_NOME_EQUIPE];                  // Nome da equipe
    char instituicao[TAM_INSTITUICAO];                  // Nome da instituição
    struct Integrante integrantes[MAX_INTEGRANTES];     // Array de integrantes da equipe
    struct Questao questoes[NUM_QUESTOES];              // Array de questões da equipe
};

// Função para ler uma string e tirar o '\n' do final dela
void lerStringTirarNovaLinha(char str[], int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Função para ler confirmação do usuário (S/N) no cadastro de equipe
bool lerConfirmacao() {
    char entrada[10];
    char letra;

    while (1) {
        printf("Deseja atualizar os dados dessa equipe? (S/N): ");
        lerStringTirarNovaLinha(entrada, sizeof(entrada));

        if (strlen(entrada) == 1) {
            letra = toupper(entrada[0]);
            if (letra == 'S') {
                return true;
            }
            if (letra == 'N') {
                return false;
            }
        }

        printf("Entrada invalida. Digite apenas S ou N.\n");
    }
}


// Função para converter uma string para letras maiúsculas
void caixaAlta(char string_origem[], char string_alterada[]) {
    int i;
    int tam = strlen(string_origem) + 1;                        // +1 para incluir o caractere nulo '\0'

    for (i = 0; i < tam; i++) {
        string_alterada[i] = toupper(string_origem[i]);         // Converte o caractere no índice i para maiúscula e armazena na string alterada
    }
}

// Algoritmo de busca para validar se a equipe já existe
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

// Função para validar o nome da equipe de acordo com as restrições
int validaNomeEquipe(struct Equipe equipes[], char nome_equipe[], int qtd_equipes) {
    int indice;

    while (1) {
        lerStringTirarNovaLinha(nome_equipe, TAM_NOME_EQUIPE);

        if (strlen(nome_equipe) < 3 || strlen(nome_equipe) > TAM_NOME_EQUIPE - 1) {
            printf("Nome da equipe deve ter entre 3 e %d caracteres. Digite novamente: ", TAM_NOME_EQUIPE - 1);
            continue;
        }

        indice = buscaEquipe(equipes, qtd_equipes, nome_equipe);

        if (indice == -1) {
            return -1;                                  // Nome novo = equipe nova
        }

        printf("A equipe '%s' ja esta cadastrada.\n", equipes[indice].nome_equipe);
        if (lerConfirmacao()) {
            return indice;                              // Nome já existe, mas usuário quer atualizar os dados
        }

        printf("Digite outro nome de equipe: ");        // Não quer atualizar, então pede outro nome de equipe
    }
}

// Função para validar o nome dos integrantes
bool validaNomePessoa(char nome[]) {
    int i;
    int tam = strlen(nome);
    bool tem_espaco = false;                              // Assumimos que não tem espaço no nome inicialmente, ou seja, nome e sobrenome separados

    if (tam < 5 || tam > TAM_NOME - 1) {                  // Verifica se o tamanho do nome está dentro do limite
        return false;
    }
    if (nome[0] == ' ' || nome[tam - 1] == ' ') {         // Verifica se o nome começa ou termina com espaço
        return false;
    }

    for (i = 0; i < tam; i++) {
        char c = nome[i];
        if (c == ' ') {                                   // Verifica se o caractere é um espaço
            tem_espaco = true;
        }
        else if (!isalpha(c) && c != '-' && c != '\'') {  // Verifica se o caractere não é uma letra, hífen ou apóstrofo
            return false;
        }
    }

    return tem_espaco;
}

// Função para validar o nome da instituição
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

// Função para ler os nomes dos integrantes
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

// Função para ler a letra da questão até ser válida e retorna seu índice
int lerQuestao() {
    char letras[] = "ABCDEFGHIJKLMN";                       // Questões válidas na ordem correta
    char entrada[10];
    char letra;
    int i;
    
    while (1) {
        printf("Digite a questao (A-N): ");
        lerStringTirarNovaLinha(entrada, sizeof(entrada));

        if (strlen(entrada) == 1) {                         // Confere se tem somente 1 letra
            letra = toupper(entrada[0]);                    // Converte para maiúscula
            
            for (i = 0; i < NUM_QUESTOES; i++) {            // Procura a letra na lista
                if (letra == letras[i]) {
                    return i;
                }
            }
        }

        printf("Questao invalida. Digite uma unica letra de A ate N.\n");
    }
}

// Função para ler o tempo em minutos da submissão até ser válido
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

// Função para ler a avaliação do judge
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

// Função para ler o nome de uma equipe
int lerEquipe(struct Equipe equipes[], int qtd_equipes) {
    char nome[TAM_NOME_EQUIPE];
    int indice;

    while (1) {
        printf("Digite o nome da equipe ou aperte ENTER para cancelar: ");
        lerStringTirarNovaLinha(nome, sizeof(nome));
        indice = buscaEquipe(equipes, qtd_equipes, nome);

        if (strlen(nome) == 0) {
            return -1;                  // Usado na função de registro para voltar para o menu
        }

        if (indice != -1) {
            return indice;              // Equipe encontrada
        }

        else {
            printf("Equipe nao encontrada.\n");
        }
    }
}

// Função para atualizar desempenho de uma equipe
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

// Função para exibir o menu e retornar a opção escolhida pelo usuário
int menu() {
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

// Função para cadastrar uma equipe
void cadastroEquipe(struct Equipe equipes[], int *qtd_equipes) {
    char nome[TAM_NOME_EQUIPE];
    int i, posicao;

    printf("\n===== CADASTRO DE EQUIPE =====\n");

    printf("Digite o nome da equipe: ");
    posicao = validaNomeEquipe(equipes, nome, *qtd_equipes);

    if (posicao == -1) {
        
        if (*qtd_equipes >= MAX_EQUIPES) {                          // Equipe nova, mas já atingiu o limite de equipes cadastradas
            printf("Limite de equipes cadastradas atingido.\n\n");
            return;
        }

        posicao = *qtd_equipes;
        strcpy(equipes[posicao].nome_equipe, nome);
    }

    printf("Digite o nome da instituicao: ");
    validaInstituicao(equipes[posicao].instituicao);
    
    for (i = 0; i < MAX_INTEGRANTES; i++) {                         // Loop dedicado para cadastrar os integrantes
        lerNomePessoa(i + 1, equipes[posicao].integrantes[i].nome);
    }

    if (posicao == *qtd_equipes) {
        (*qtd_equipes)++;                                           // Só incrementa se for equipe nova
        printf("\nEquipe cadastrada com sucesso!\n\n");
    }
    else {
        printf("\nEquipe atualizada com sucesso!\n\n");
    }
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

    // Coloca todas as instituições em letra maiúscula pra agrupar todas as equipes (unirio = UNIRIO = Unirio)
    for (i = 0; i < qtd_equipes; i++) {
        caixaAlta(equipes[i].instituicao, atual_alta);

        // Quando a comparação dá igual, o índice i é guardado na posição 'encontradas' do array indices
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

    // Selection sort para ordenar os índices pelo nome das equipes em ordem alfabética
    // Para cada posição i, procuramos entre as equipes que sobraram de uma mesma instituição pela de "menor" nome para trazê-la pra posição i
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

        // Quando 'menor' =! i, trocamos as posições e colocamos a "menor" letra em primeiro seguindo ASCII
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

        // Atualiza a posição apenas se a equipe atual não estiver empatada com a anterior
        if (i == 0 || vemAntesNoPlacar(equipes, indices[i - 1], eq)) {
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
        int opcao = menu();                           // Exibe o menu e obtém a opção escolhida pelo usuário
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
