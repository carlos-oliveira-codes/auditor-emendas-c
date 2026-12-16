#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <locale.h>
#endif

void configurar_acentos(void) {
    #ifdef _WIN32
        SetConsoleOutputCP(1252);
        SetConsoleCP(1252);
    #else
        setlocale(LC_CTYPE, "");
#endif
}

#define MAX_LINHA 4096
#define MAX_ESTADOS 40

typedef struct {
    char nome[40];
    int qtdEmendas;
    double totalEmpenhado;
    double totalPago;
} Estado;

/* ===================== PARTE DA PESSOA A ===================== */

void limparTerminal(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void pausar(void) {
    printf("\nPressione ENTER...");
    getchar();
}

void LimparQuebraLinha(char *linha){
    size_t len = strlen(linha);

    while (len>0 && (linha[len-1]=='\n' || linha[len-1]=='\r')){
      linha[len-1] = '\0';
      len--;
    }

}

int ExtrairColuna(const char *linha, int idDesejado, char *destino, size_t tamMax){

    int colAtual=0,dentroAspas=0;
    size_t posDest = 0;

    if (tamMax == 0) return 0;
    
    destino[0] = '\0';

    for(int i=0;linha[i]!='\0';i++){
      if (linha[i] == '\"'){
        dentroAspas = !dentroAspas;
        continue;
      }
      if (linha[i]==';' && !dentroAspas){
        if (colAtual == idDesejado){
          break;
        } else {
          colAtual++;
        }
        continue;
      }
      if (colAtual == idDesejado) {
            if (posDest + 1 < tamMax) {
                destino[posDest++] = linha[i];
            }
      }

      
    }
    destino[posDest] = '\0';
    return (colAtual == idDesejado) ? 1 : 0;
}

int ConverterMoedaParaDouble(const char *texto,double *saida){
  char copia[64];
  size_t j = 0;

  if (texto == NULL || saida == NULL) return 0;

  for (size_t i=0; texto[i]!='\0';i++){

    char c = texto[i];

    if (c=='.'){
      continue; // ignorar
    }
    if (c==','){
      c='.';
    }
    if (j+1<sizeof(copia)){
      copia[j++]=c;
    }else{
      return 0;
    }
  }
  copia[j]='\0';

  if (copia[0] == '\0') return 0;

  char *fim = NULL;
  double valor = strtod(copia,&fim);

  if (fim == copia || *fim != '\0') {
        return 0;
    }

  *saida = valor;
  return 1;

}

void RegistrarEmenda(
    Estado estados[],
    int *qtdEstados,
    int *totalValidas,
    int *totalDescartadas,
    int okUf,
    const char *uf,
    int convEmp,
    double empenhado,
    int convPago,
    double pago
) {
  if (!okUf || !convEmp || !convPago || uf[0] == '\0') {
        (*totalDescartadas)++;
        return;
  }

  (*totalValidas)++;

  for (int i = 0; i < *qtdEstados; i++) {
        if (strcmp(estados[i].nome, uf) == 0) {
            estados[i].qtdEmendas++;
            estados[i].totalEmpenhado += empenhado;
            estados[i].totalPago += pago;
            return;
        }
  }

  if (*qtdEstados < 40) {
        strcpy(estados[*qtdEstados].nome, uf);
        estados[*qtdEstados].qtdEmendas = 1;
        estados[*qtdEstados].totalEmpenhado = empenhado;
        estados[*qtdEstados].totalPago = pago;
        (*qtdEstados)++;
    } else {
        (*totalDescartadas)++;
  }

}

void ExtrairDados(char *linha, 
  Estado estados[], 
  int *qtdEstados,
  int *totalValidas,
  int *totalDescartadas
){
    LimparQuebraLinha(linha);
    if (linha[0] == '\0') return;

        char uf[40];
        char empTexto[64];
        char pagoTexto[64];

        int okUf = ExtrairColuna(linha, 11, uf, sizeof(uf));
        int okEmp = ExtrairColuna(linha, 23, empTexto, sizeof(empTexto));
        int okPago = ExtrairColuna(linha, 25, pagoTexto, sizeof(pagoTexto));

        double empVal = 0.0;
        double pagoVal = 0.0;

        int convEmp = okEmp && ConverterMoedaParaDouble(empTexto, &empVal);
        int convPago = okPago && ConverterMoedaParaDouble(pagoTexto, &pagoVal);

        RegistrarEmenda(
            estados,
            qtdEstados,
            totalValidas,
            totalDescartadas,
            okUf,
            uf,
            convEmp,
            empVal,
            convPago,
            pagoVal
        );
}

double calculaTaxaExecucao(double pago, double empenhado)
{
    if (empenhado <= 0)
    {
        printf("\nValor empenhado invalido!\n");
        return 0;
    }
    return (pago / empenhado) * 100;
}

int resumoGeral(int totalValidas, int totalDescartadas, const Estado estados[], int qtdEstados)
{
    limparTerminal();
    printf("\n\n__________________________________________________________\n");
    printf("                   RESUMO GERAL BRASIL");
    printf("\n__________________________________________________________\n");

    if (totalValidas <= 0)
    {
        printf("\nNao existem emendas validas registradas!\n");
        return 0;
    }
    else
    {
        printf("Emendas validas = %d", totalValidas);
        printf("\nEmendas invalidas = %d", totalDescartadas);
    }

    double somaEmpenhados = 0;
    double somaPagos = 0;
    for (int i = 0; i < qtdEstados; i++)
    {
        somaEmpenhados += estados[i].totalEmpenhado;
        somaPagos += estados[i].totalPago;
    }

    double mediaEmpenhados = somaEmpenhados / totalValidas;
    double mediaPagos = somaPagos / totalValidas;
    double taxaExecucao = calculaTaxaExecucao(somaPagos, somaEmpenhados);
    double RestosaPagar = somaEmpenhados - somaPagos;

    printf("\nQuantidade de estados registrados: %d", qtdEstados);
    printf("\n\nSoma total de valores empenhados: R$%.2f", somaEmpenhados);
    printf("\nSoma total de valores pagos: R$%.2f", somaPagos);
    if (RestosaPagar >= 0)
    {
        printf("\nRestos a Pagar total: R$%.2f", RestosaPagar);
    }
    else
    {
        printf("\nNao houve restos a pagar na totalidade do Brasil!");
    }
    printf("\n\nMedia de valores Empenhados: R$%.2f", mediaEmpenhados);
    printf("\nMedia de valores pagos: R$%.2f", mediaPagos);

    printf("\n\nTaxa de Execucao orcamentaria global: %.2f%%", taxaExecucao);
    printf("\n__________________________________________________________\n");
    return 1;
}

void tabelaPorEstado(const Estado estados[], int qtdEstados){
    limparTerminal();
    printf("\n|%-20.20s| Emendas |  Total Empenhado  |     Total Pago    | Valor medio p/ Emenda | Taxa de Execucao |", "UF");

    for (int i = 0; i < qtdEstados; i++){
        double mediaPorEmenda = (estados[i].totalEmpenhado)/(estados[i].qtdEmendas);
        printf("\n|%-20.20s|  %05d  |   %14.2f  |   %14.2f  |      %12.2f     |      %3.2f%%      |", estados[i].nome, estados[i].qtdEmendas, estados[i].totalEmpenhado, estados[i].totalPago, mediaPorEmenda, calculaTaxaExecucao(estados[i].totalPago, estados[i].totalEmpenhado));
    }

}

int main(void) {
    static Estado estados[MAX_ESTADOS];
    int qtdEstados = 0;
    int totalValidas = 0;
    int totalDescartadas = 0;

    FILE *fp = fopen("EmendasParlamentares.csv", "r");
    if (fp == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir o CSV.\n");
        return 1;
    }

    char linha[MAX_LINHA];

    // Descarta a linha de cabecalho
    if (fgets(linha, sizeof(linha), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    while (fgets(linha, MAX_LINHA, fp) != NULL) {
        ExtrairDados(
            linha,
            estados,
            &qtdEstados,
            &totalValidas,
            &totalDescartadas
        );
    }

    fclose(fp);

    //Inclui a ASCII extendida
    configurar_acentos();

    /* === MENU === */
    int opcao;

    do
    {
        limparTerminal();
        printf("\n___________________________________________________");
        printf("\n          ANALISADOR DE EMENDAS (POR UF)");
        printf("\n___________________________________________________");
        printf("\n\n(1) Resumo Geral Brasil");
        printf("\n(2) Tabela Completa por estado");
        printf("\n(3) Destaques (Maior e Menor destinos de recursos)");
        printf("\n(4) Salvar Relatorio em .txt");
        printf("\n(0) Sair");
        printf("\n___________________________________________________");
        printf("\nDigite (apenas numeros): ");

        // Scanf com protecao
        if (scanf("%d", &opcao) != 1)
        {
            opcao = -1;
        }
        limparBuffer();

        switch (opcao)
        {
        case 1:
            resumoGeral(totalValidas, totalDescartadas, estados, qtdEstados);
            pausar();
            break;
        case 2:
            tabelaPorEstado(estados, qtdEstados);
            pausar();
            break;
        case 3:
            break;
        case 4:
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("OPCAO INVALIDA\n");
            pausar();
            break;
        }

    } while (opcao != 0);

    return 0;
}
