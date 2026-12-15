#include <stdio.h>
#include <stdlib.h>

void limpar_terminal(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main(){
    
    int entradaUsuario;
    
    do{
        printf("\n==================================================================\n"
       "             AUDITOR DE EMENDAS PARLAMENTARES (CSV)\n"
       "==================================================================\n"
       "1 - Resumo Geral das Emendas\n"
       "2 - Top 10 Parlamentares (Maior Valor Empenhado)\n"
       "3 - Top 10 Parlamentares (Menor Quantidade de Emendas)\n"
       "4 - Consultar Relatorio por Estado (UF)\n"
       "5 - Buscar Parlamentar por Nome\n"
       "6 - Exportar Relatorio Completo (.txt)\n"
       "7 - Consultar Valor Empenhado por Area de Atuacao\n"
       "0 - Sair\n"
       "==================================================================\n"
       "Escolha uma opcao: ");
        scanf("%d",&entradaUsuario);
        
        switch (entradaUsuario){
            case 0:
                printf("Programa encerrado\n");
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            default:
                printf("Insira um numero de 0 a 7 correspodente a uma das opcoes\n");
                break;
        }
       
        
    }while(entradaUsuario!=0);
    
    
    
    return 0;
}
