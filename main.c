#include <stdio.h>

#define VERMELHO "\033[31m"
#define VERDE    "\033[32m"
#define AMARELO  "\033[33m"
#define CIANO    "\033[36m"
#define NEGRITO  "\033[1m"
#define RESET    "\033[0m"
#define MAX_HISTORICO 5


float hist_temperatura[MAX_HISTORICO];
float hist_energia[MAX_HISTORICO];
int hist_comunicacao[MAX_HISTORICO];
int total_leituras = 0;
float temperatura = 0;
float energia = 0;
int comunicacao = 0; 



void inserirDados() {
    if (total_leituras < MAX_HISTORICO) {
    hist_temperatura[total_leituras] = temperatura;
    hist_energia[total_leituras]     = energia;
    hist_comunicacao[total_leituras] = comunicacao;
    total_leituras++;
} else {
    int i;
    for (i = 0; i < MAX_HISTORICO - 1; i++) {
        hist_temperatura[i] = hist_temperatura[i + 1];
        hist_energia[i]     = hist_energia[i + 1];
        hist_comunicacao[i] = hist_comunicacao[i + 1];
    }
    hist_temperatura[MAX_HISTORICO - 1] = temperatura;
    hist_energia[MAX_HISTORICO - 1]     = energia;
    hist_comunicacao[MAX_HISTORICO - 1] = comunicacao;
}
    printf("\n--- INSERIR DADOS DA MISSAO ---\n");
 
    printf("Digite a temperatura da nave: ");
    scanf("%f", &temperatura);
 
    printf("Digite a porcentagem de energia: ");
    scanf("%f", &energia);
 
    printf("Status da comunicacao (1 = ativo / 0 = inativo): ");
    scanf("%d", &comunicacao);
 
    printf("\nDados salvos com sucesso!\n");
}
 

void visualizarStatus() {
    printf(AMARELO "\n--- STATUS ATUAL DA MISSAO ---\n" RESET);
 
    
    if (temperatura > 80) {
        printf("Temperatura: " VERMELHO "%.1f graus (ALTA)\n" RESET, temperatura);
    } else {
        printf("Temperatura: " VERDE "%.1f graus (OK)\n" RESET, temperatura);
    }
 
    
    if (energia < 20) {
        printf("Energia: " VERMELHO "%.1f%% (BAIXA)\n" RESET, energia);
    } else {
        printf("Energia: " VERDE "%.1f%% (OK)\n" RESET, energia);
    }
 
    
    if (comunicacao == 1) {
        printf("Comunicacao: " VERDE "ATIVA\n" RESET);
    } else {
        printf("Comunicacao: " VERMELHO "INATIVA\n" RESET);
    }
}
 

void executarAnalise() {
    printf(AMARELO "\n ANALISE AUTOMATICA \n" RESET);
 
    int tudo_Ok = 1; 
 
    if (temperatura > 80) {
        printf(VERMELHO "[ALERTA] Superaquecimento detectado! Temperatura: %.1f\n" RESET, temperatura);
        tudo_Ok = 0;
    }
 
    
    if (energia < 20) {
        printf(VERMELHO "[ALERTA] Nivel de energia baixo! Ativar economia de energia.\n" RESET);
        tudo_Ok = 0;
    }
 
    
    if (comunicacao == 0) {
        printf(VERMELHO "[ALERTA] Falha de comunicacao detectada!\n" RESET);
        tudo_Ok = 0;
    }
 
    
    if (tudo_Ok == 1) {
        printf(VERDE "Tudo certo! Nenhum problema encontrado.\n" RESET);
    }
}
 
void verHistorico(){
    printf(AMARELO "\n--- HISTORICO DE LEITURAS ---\n" RESET);
    if (total_leituras == 0) {
        printf("Nenhuma leitura registrada ainda.\n");
        return;
    }
    int i;
    for (i = 0; i < total_leituras; i++) {
        printf("Leitura %d:\n", i + 1);
        printf("  Temperatura: %.1f graus\n", hist_temperatura[i]);
        printf("  Energia: %.1f%%\n", hist_energia[i]);
        printf("  Comunicacao: %s\n", hist_comunicacao[i] == 1 ? "ATIVA" : "INATIVA");
    }
}
int main() {
    int opcao;
 
   
    printf(CIANO NEGRITO "   SISTEMA DE MONITORAMENTO ESPACIAL    \n" RESET);
   
 
   
    do {
        printf(AMARELO "\n--- MENU PRINCIPAL ---\n" RESET);
        printf("1 - Inserir dados\n");
        printf("2 - Visualizar status\n");
        printf("3 - Executar analise\n");
        printf("4 - Ver historico de leituras\n");
        printf("5 - Encerrar sistema\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
 
        switch (opcao) {
            case 1:
                inserirDados();
                break;
            case 2:
                visualizarStatus();
                break;
            case 3:
                executarAnalise();
                break;
            case 4:
                verHistorico();
                break;
            case 5:
                printf(CIANO "\nEncerrando o sistema!\n" RESET);
                break;
            default:
                printf(VERMELHO "\nOpcao invalida! Tente novamente.\n" RESET);
            
        }
 
    } while (opcao != 5);
 
    return 0;
}