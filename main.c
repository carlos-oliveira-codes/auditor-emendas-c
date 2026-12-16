#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Bibliotecas especificas de cada sistema operacional para lidar com acentuação */
#ifdef _WIN32
    #include <windows.h>
#else
    #include <locale.h>
#endif

/* Configura para exibir corretamente os acentos do arquivo CSV. */
void configurar_acentos(void) {
    #ifdef _WIN32
        SetConsoleOutputCP(1252);
        SetConsoleCP(1252);
    #else
        setlocale(LC_CTYPE, "");
    #endif
}

/* Limites fixos de memoria*/
#define MAX_LINHA 4096   /* Tamanho para suportar linhas longas do CSV */
#define MAX_ESTADOS 40   /* Espaco com sobra para os 27 estados e categorias extras (Multiplo, Sem informacao) */

/* Struct Estado: os dados das emendas são guardados por Estado (UF).*/
typedef struct {
    char nome[40];          /* Nome da UF ou categoria (ex: "SAO PAULO", "PERNAMBUCO") */
    int qtdEmendas;         /* Quantidade total de emendas validas daquela UF */
    double totalEmpenhado;  /* Soma dos valores empenhados (prometidos no orcamento) */
    double totalPago;       /* Soma dos valores efetivamente pagos */
} Estado;

/* Limpa a tela do console*/
void limparTerminal(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/* Descarta qualquer caractere que sobrou no buffer do teclado */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Segura o resultado na tela ate o usuario pressionar algo */
void pausar(void) {
    printf("\nPressione ENTER...");
    getchar();
}

/* Remove os caracteres invisiveis de quebra de linha ('\n' e '\r') das linhas do CSV */
void LimparQuebraLinha(char *linha){
    size_t len = strlen(linha);

    while (len>0 && (linha[len-1]=='\n' || linha[len-1]=='\r')){
      linha[len-1] = '\0';
      len--;
    }

}

/* Extrai o texto de uma coluna da linha do CSV, percorre caractere por caractere controlando se esta dentro ou fora de aspas. Retorna 1 se encontrou a coluna pedida, ou 0 se a linha acabou antes dela. */
int ExtrairColuna(const char *linha, int idDesejado, char *destino, size_t tamMax){

    int colAtual=0,dentroAspas=0;
    size_t posDest = 0;

    if (tamMax == 0) return 0;
    
    destino[0] = '\0';

    for(size_t i=0;linha[i]!='\0';i++){
      if (linha[i] == '\"'){
        dentroAspas = !dentroAspas;
        continue;
      }

      /* So considera ';' como divisor de coluna quando esta FORA de aspas */
      if (linha[i]==';' && !dentroAspas){
        if (colAtual == idDesejado){
          break;
        } else {
          colAtual++;
        }
        continue;
      }

      /* Copia o caractere caso estejamos na coluna certa, respeitando o limite do vetor */
      if (colAtual == idDesejado) {
            if (posDest + 1 < tamMax) {
                destino[posDest++] = linha[i];
            }
      }

      
    }
    destino[posDest] = '\0'; /* Finaliza a string extraida com o \0 */
    return (colAtual == idDesejado) ? 1 : 0;
}

/* Converte um valor monetario no formato brasileiro (ex: "150.000,00") para double.
 */
int ConverterMoedaParaDouble(const char *texto,double *saida){
  char copia[64];
  size_t j = 0;

  if (texto == NULL || saida == NULL) return 0;

  for (size_t i=0; texto[i]!='\0';i++){

    char c = texto[i];

    if (c=='.'){
      continue; /* Ignora ponto de milhar */
    }
    if (c==','){
      c='.';    /* Converte virgula decimal para o padrao da linguagem C */
    }
    if (j+1<sizeof(copia)){
      copia[j++]=c;
    }else{
      return 0;
    }
  }
  copia[j]='\0';

  if (copia[0] == '\0') return 0;

  /* strtod aponta 'fim' para onde parou de ler; se nao chegou no '\0', sobrou lixo */
  char *fim = NULL;
  double valor = strtod(copia,&fim);

  if (fim == copia || *fim != '\0') {
        return 0;
    }

  *saida = valor;
  return 1;

}

/*
 * Valida os dados de uma emenda e acumula no vetor estados[].
 * Se a UF ja existir no vetor, apenas soma os valores nela.
 */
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
  /* Se qualquer campo obrigatorio falhou, descarta a linha. */
  if (!okUf || !convEmp || !convPago || uf[0] == '\0') {
        (*totalDescartadas)++;
        return;
  }

  (*totalValidas)++;

  /* Procura se essa UF ja foi cadastrada anteriormente */
  for (int i = 0; i < *qtdEstados; i++) {
        if (strcmp(estados[i].nome, uf) == 0) {
            estados[i].qtdEmendas++;
            estados[i].totalEmpenhado += empenhado;
            estados[i].totalPago += pago;
            return;
        }
  }

  /* Quando UF ainda nao existe, cadastra ela na proxima posicao livre do vetor */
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

/* Realiza o processamento completo de UMA linha do CSV */
void ExtrairDados(char *linha, 
  Estado estados[], 
  int *qtdEstados,
  int *totalValidas,
  int *totalDescartadas
){
    LimparQuebraLinha(linha);
    if (linha[0] == '\0') return; /* Ignora linhas totalmente em branco */

        char uf[40];
        char empTexto[64];
        char pagoTexto[64];

        /* Indices das colunas no CSV oficial do Portal da Transparencia */
        int okUf = ExtrairColuna(linha, 11, uf, sizeof(uf));
        int okEmp = ExtrairColuna(linha, 23, empTexto, sizeof(empTexto));
        int okPago = ExtrairColuna(linha, 25, pagoTexto, sizeof(pagoTexto));

        double empVal = 0.0;
        double pagoVal = 0.0;

        /* So tenta converter para numero se a extracao da coluna deu certo */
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

/* Calcula qual percentual do valor empenhado foi pago. */
double calculaTaxaExecucao(double pago, double empenhado)
{
    if (empenhado <= 0)
    {
        printf("\nValor empenhado invalido!\n");
        return 0;
    }
    return (pago / empenhado) * 100;
}

/* Faz o Resumo Geral */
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

/* Cria a Tabela por Estados */
void tabelaPorEstado(const Estado estados[], int qtdEstados){
    limparTerminal();
    printf("\n|%-20.20s| Emendas |  Total Empenhado  |     Total Pago    | Valor medio p/ Emenda | Taxa de Execucao |", "UF");

    for (int i = 0; i < qtdEstados; i++){
        double mediaPorEmenda = (estados[i].totalEmpenhado)/(estados[i].qtdEmendas);
        printf("\n|%-20.20s|  %05d  |   %14.2f  |   %14.2f  |      %12.2f     |      %3.2f%%      |", estados[i].nome, estados[i].qtdEmendas, estados[i].totalEmpenhado, estados[i].totalPago, mediaPorEmenda, calculaTaxaExecucao(estados[i].totalPago, estados[i].totalEmpenhado));
    }

}

/* Procura e Mostra os Estados com destaques */
void destaques(const Estado estados[], int qtdEstados){

    limparTerminal();

    if (qtdEstados <= 0){
        printf("\nNenhum estado registrado!\n");
        return;
    }

    double maiorEmpenhado = 0;
    double menorEmpenhado = 9999999999999999999.0;
    char nomeMaiorEmpenhado[40];
    char nomeMenorEmpenhado[40];
    int maisEmendas = 0;
    char nomeMaisEmendas[40];
    double maiorTaxa = 0;
    char nomeMaiorTaxa[40];

    for (int i = 0; i < qtdEstados; i++){
        /* Ignora os Estados cadastrados como "Multiplo" e "Sem informacao" para que os destaques reflitam apenas os 27 estados reais */
        if (strstr(estados[i].nome, "ltiplo") != NULL || strncmp(estados[i].nome, "Sem informa", 11) == 0){
            continue;
        }
        if(estados[i].totalEmpenhado > maiorEmpenhado){
            maiorEmpenhado = estados[i].totalEmpenhado;
            strcpy(nomeMaiorEmpenhado, estados[i].nome);
        }
        if(estados[i].totalEmpenhado < menorEmpenhado){
            menorEmpenhado = estados[i].totalEmpenhado;
            strcpy(nomeMenorEmpenhado, estados[i].nome);
        }
        if(estados[i].qtdEmendas > maisEmendas){
            maisEmendas = estados[i].qtdEmendas;
            strcpy(nomeMaisEmendas, estados[i].nome);
        }
        if(calculaTaxaExecucao(estados[i].totalPago, estados[i].totalEmpenhado) > maiorTaxa){
            maiorTaxa = calculaTaxaExecucao(estados[i].totalPago, estados[i].totalEmpenhado);
            strcpy(nomeMaiorTaxa, estados[i].nome);
        }
    }

    printf("\n\n__________________________________________________________\n");
    printf("                   ESTADOS DESTAQUES");
    printf("\n__________________________________________________________\n");
    printf("\nEstado com maior valor Empenhado:\n");
    printf("UF: %s | R$%.2f", nomeMaiorEmpenhado, maiorEmpenhado);
    printf("\n\nEstado com menor valor Empenhado:\n");
    printf("UF: %s | R$%.2f", nomeMenorEmpenhado, menorEmpenhado);
    printf("\n\nEstado com mais Emendas:\n");
    printf("UF: %s | %d emendas", nomeMaisEmendas, maisEmendas);
    printf("\n\nEstado com maior taxa de Execucao:\n");
    printf("UF: %s | Taxa: %.2f%%", nomeMaiorTaxa, maiorTaxa);

}

int main(void) {
    /* static ja inicializa o vetor zerado */
    static Estado estados[MAX_ESTADOS];
    int qtdEstados = 0;
    int totalValidas = 0;
    int totalDescartadas = 0;

    /* Abre o arquivo CSV */
    FILE *fp = fopen("EmendasParlamentares.csv", "r");
    if (fp == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir o CSV.\n");
        return 1;
    }

    char linha[MAX_LINHA];

    /* Lê e descarta a primeira linha */
    if (fgets(linha, sizeof(linha), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    /* Processa o arquivo linha por linha, acumulando os totais no vetor estados[] */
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

    /* Configura para permitir caracteres com acento */
    configurar_acentos();

    /* Menu */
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
        printf("\n(0) Sair");
        printf("\n___________________________________________________");
        printf("\nDigite (apenas numeros): ");
        scanf("%d", &opcao);

        /* Limpa sempre o '\n' do buffer */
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
            destaques(estados, qtdEstados);
            pausar();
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
