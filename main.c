#include <stdio.h>

// Função para exibir o menu e retornar a opção escolhida pelo usuário
int Menu() {
    int opcao;
    printf("===== MENU =====\n");               // Cada número representa uma opção do menu
    printf("1. Cadastro de equipe\n");
    printf("2. Busca por instituicao\n");
    printf("3. Registro de submissao\n");
    printf("4. Apresentacao do placar\n");
    printf("5. Sair\n");                        // Caso escolha 5, o programa será encerrado
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    return opcao;
}

int main() {
    Menu();

    return 0;
}