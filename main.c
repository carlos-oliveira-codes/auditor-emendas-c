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
        ProcessarLinha(
            linha,
            estados,
            MAX_ESTADOS,
            &qtdEstados,
            &totalValidas,
            &totalDescartadas
        );
    }

    fclose(fp);

    configurar_acentos();

    for (int i = 0; i < qtdEstados; i++) {
        printf("%-22s | Qtd: %6d | Emp: R$ %14.2f | Pago: R$ %14.2f\n",
               estados[i].nome, estados[i].qtdEmendas,
               estados[i].totalEmpenhado, estados[i].totalPago);
    }

    return 0;
}
    
