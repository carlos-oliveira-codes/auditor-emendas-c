# 📊 Analisador de Emendas Parlamentares por Estado (CSV)

![Linguagem](https://img.shields.io/badge/Linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Padrão](https://img.shields.io/badge/Padr%C3%A3o-C99-blue?style=for-the-badge)
![Compilador](https://img.shields.io/badge/Compilador-GCC%20%2F%20MinGW-brightgreen?style=for-the-badge)

Aplicação de linha de comando desenvolvida em **C puro (C99)** para leitura, agrupamento e análise estatística de arquivos CSV reais do **Portal da Transparência do Governo Federal** (*Emendas Parlamentares*).

Projeto desenvolvido como trabalho prático para a disciplina de **Introdução à Programação / Laboratório de Programação (UFPB)**, aplicando fundamentos da linguagem C — com uso obrigatório de `struct` e **zero alocação dinâmica de memória**.

---

## 🎯 Sobre o Projeto

O arquivo público `EmendasParlamentares.csv` reúne mais de **95 mil registros** e 29 colunas, dificultando a leitura direta por cidadãos comuns. O **Analisador de Emendas por Estado** lê o arquivo linha a linha em memória constante (acumulando os dados em um vetor fixo de `struct Estado`) e cruza o **Valor Empenhado** (recurso reservado/prometido no orçamento) com o **Valor Pago** (recurso efetivamente entregue), calculando:

- Total de emendas válidas processadas e registros descartados;
- Volume total empenhado, total pago e **valor médio por emenda**;
- **Taxa de execução orçamentária (%)** no panorama nacional e por Estado (UF);
- Destaques comparativos (maior e menor destino de recursos, mais emendas e melhor taxa de pagamento);
- Exportação automática do relatório consolidado em arquivo texto (`.txt`).

---

## ✨ Funcionalidades do Menu

| Opção | Descrição |
| :---: | :--- |
| **1** | **Resumo Geral do Brasil:** exibe totais de emendas válidas/descartadas, quantidade de UFs identificadas, soma empenhada, soma paga, valor médio por emenda e índice global de execução (%). |
| **2** | **Tabela Completa por Estado:** lista todas as UFs em tabela alinhada com quantidade de emendas, total empenhado, total pago, média por emenda e taxa de execução (%). |
| **3** | **Destaques (Maior e Menor):** identifica automaticamente o estado com maior valor empenhado, menor valor empenhado, maior número de emendas e maior taxa de pagamento (%). |
| **4** | **Salvar Relatório em Arquivo (`.txt`):** gera o arquivo `relatorio_estados.txt` contendo o resumo geral, os destaques e a tabela completa formatada. |
| **0** | **Sair:** encerra a execução do programa de forma limpa. |

---

## 🚀 Como Compilar e Executar

1. Baixe o arquivo **`EmendasParlamentares.csv`** no [Portal da Transparência](https://portaldatransparencia.gov.br/download-de-dados/emendas-parlamentares) e coloque-o na mesma pasta do `main.c`.
2. Compile com GCC usando flags estritas de verificação:

```bash
gcc -Wall -Wextra -Wconversion -std=c99 main.c -o analisador
```

3. Execute no terminal:

```powershell
# Windows (PowerShell)
.\analisador.exe

# Linux / macOS
./analisador
```

---

## 📝 Licença

Este projeto tem finalidade exclusivamente acadêmica e educacional. Os dados utilizados são públicos e provenientes do Portal da Transparência do Governo Federal.
