#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===============================================
// PROGRAMA: Sistema Bancário Simples - Versão Completa
// AUTOR: Lucas Ferreira Souza
// DESCRIÇÃO: Simula um sistema bancário básico com
// depósito, saque, saldo, extrato e estatísticas.
// ===============================================

int main() {
    int opcao;
    float saldo = 500.0, valor;
    char senha[10] = "1234";  // senha padrão
    char entrada[10];
    int autenticado = 0;
    float transacoes[100];
    char tipoTransacao[100][15];
    int contador = 0;
    float totalMovimentado = 0.0;
    float maiorDeposito = 0.0, maiorSaque = 0.0;
    char confirmacao;

    printf("=============================================\n");
    printf("       BEM-VINDO AO BANCO LFS DIGITAL        \n");
    printf("=============================================\n");

    // Autenticação simples
    printf("\nDigite sua senha para acessar: ");
    scanf("%s", entrada);

    if (strcmp(entrada, senha) == 0) {
        autenticado = 1;
        printf("\nAcesso autorizado! Bem-vindo(a)!\n");
    } else {
        printf("\nSenha incorreta. Encerrando o programa.\n");
        return 0;
    }

    // Loop principal
    while (autenticado == 1) {
        printf("\n---------------------------------------------\n");
        printf("                 MENU PRINCIPAL              \n");
        printf("---------------------------------------------\n");
        printf("1 - Depositar\n");
        printf("2 - Sacar\n");
        printf("3 - Ver saldo\n");
        printf("4 - Extrato de transações\n");
        printf("5 - Estatísticas da conta (BÔNUS)\n");
        printf("6 - Sair\n");
        printf("---------------------------------------------\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("\nDigite o valor do depósito: R$ ");
                scanf("%f", &valor);
                if (valor > 0) {
                    saldo += valor;
                    transacoes[contador] = valor;
                    strcpy(tipoTransacao[contador], "Depósito");
                    contador++;
                    totalMovimentado += valor;
                    if (valor > maiorDeposito)
                        maiorDeposito = valor;
                    printf("Depósito de R$ %.2f realizado com sucesso!\n", valor);
                } else {
                    printf("Valor inválido. Tente novamente.\n");
                }
                break;

            case 2:
                printf("\nDigite o valor do saque: R$ ");
                scanf("%f", &valor);
                if (valor > 0 && valor <= saldo) {
                    saldo -= valor;
                    transacoes[contador] = valor;
                    strcpy(tipoTransacao[contador], "Saque");
                    contador++;
                    totalMovimentado += valor;
                    if (valor > maiorSaque)
                        maiorSaque = valor;
                    printf("Saque de R$ %.2f realizado com sucesso!\n", valor);
                } else if (valor > saldo) {
                    printf("Saldo insuficiente!\n");
                } else {
                    printf("Valor inválido.\n");
                }
                break;

            case 3:
                printf("\nSeu saldo atual é: R$ %.2f\n", saldo);
                break;

            case 4:
                printf("\n---------- EXTRATO DE TRANSAÇÕES ----------\n");
                if (contador == 0) {
                    printf("Nenhuma transação registrada.\n");
                } else {
                    for (int i = 0; i < contador; i++) {
                        printf("%d. %s de R$ %.2f\n", i + 1, tipoTransacao[i], transacoes[i]);
                    }
                }
                printf("-------------------------------------------\n");
                break;

            case 5:
                printf("\n========== ESTATÍSTICAS DA CONTA ==========\n");
                printf("Total movimentado: R$ %.2f\n", totalMovimentado);
                printf("Maior depósito:    R$ %.2f\n", maiorDeposito);
                printf("Maior saque:       R$ %.2f\n", maiorSaque);
                printf("===========================================\n");
                break;

            case 6:
                printf("\nTem certeza que deseja sair? (S/N): ");
                scanf(" %c", &confirmacao);
                if (confirmacao == 'S' || confirmacao == 's') {
                    printf("\nEncerrando o sistema...\n");
                    printf("Obrigado por utilizar o Banco LFS Digital!\n");
                    autenticado = 0;
                } else {
                    printf("\nRetornando ao menu principal...\n");
                }
                break;

            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    }

    return 0;
}
