# 📊 Auditor de Emendas Parlamentares (CSV)

![Linguagem](https://img.shields.io/badge/Linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Padrão](https://img.shields.io/badge/Padr%C3%A3o-C99-blue?style=for-the-badge)
![Compilador](https://img.shields.io/badge/Compilador-GCC%20%2F%20MinGW-brightgreen?style=for-the-badge)
![Memória](https://img.shields.io/badge/Aloca%C3%A7%C3%A3o-Est%C3%A1tica%20(Zero%20Malloc)-orange?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Em%20Desenvolvimento-yellow?style=for-the-badge)

Aplicação de linha de comando desenvolvida em **C puro (C99)** para leitura, auditoria e análise estatística de arquivos CSV reais do **Portal da Transparência do Governo Federal** (*Emendas Parlamentares*).

Projeto desenvolvido como trabalho prático para a disciplina de **Introdução à Programação / Laboratório de Programação (UFPB)**, aplicando fundamentos da linguagem C sem alocação dinâmica de memória.

---

## 🎯 Sobre o Projeto

Os arquivos públicos de emendas parlamentares possuem dezenas de milhares de linhas e dezenas de colunas, o que dificulta a análise rápida por cidadãos comuns. O **Auditor de Emendas Parlamentares** processa toda a base de dados em frações de segundo e cruza o **Valor Empenhado** (recurso reservado/prometido no orçamento) com o **Valor Pago** (recurso efetivamente entregue), calculando:

* Volume total e valor médio por emenda;
* **Taxa de execução orçamentária (%)** por parlamentar, por estado e no panorama geral;
* Rankings comparativos entre parlamentares;
* Consultas rápidas por estado ou por nome parcial do autor;
* Exportação de relatório consolidado em arquivo texto (`.txt`).

---

## ✨ Funcionalidades

Após carregar o arquivo CSV informado por linha de comando, o programa disponibiliza o seguinte menu interativo:

```text
====================================================
       AUDITOR DE EMENDAS PARLAMENTARES (CSV)
====================================================
1 - Resumo Geral das Emendas
2 - Top 10 Parlamentares (Maior Valor Empenhado)
3 - Top 10 Parlamentares (Menor Quantidade de Emendas)
4 - Consultar Relatorio por Estado (UF)
5 - Buscar Parlamentar por Nome
6 - Exportar Relatorio Completo (.txt)
0 - Sair
====================================================
```

| Opção | Descrição |
| :---: | :--- |
| **1** | Exibe totais de emendas válidas/descartadas, soma empenhada, soma paga, média por emenda e índice global de execução (%). |
| **2** | Ordena os parlamentares pelo maior volume financeiro empenhado e exibe o **Top 10** em tabela alinhada. |
| **3** | Ordena os parlamentares pela menor quantidade de emendas registradas e exibe o **Top 10** correspondente. |
| **4** | Filtra os dados por nome do estado (busca parcial *case-insensitive*) ou lista todos os estados digitando `TODAS`. |
| **5** | Busca parlamentares por nome completo ou parcial, ignorando diferenças entre maiúsculas e minúsculas. |
| **6** | Gera o arquivo `relatorio_auditoria.txt` com o resumo geral e os rankings consolidados. |

---

## 🏗️ Arquitetura e Engenharia em C

O sistema foi projetado para processar arquivos grandes (~95 mil linhas / ~48 MB) mantendo consumo de memória extremamente baixo e previsível:

* **Zero Alocação Dinâmica (`malloc`/`free`):** em vez de carregar todas as linhas do CSV na RAM, o programa realiza leitura em *streaming* linha a linha com `fgets` para uma única `struct Emenda` temporária, acumulando os resultados em arrays `static` de tamanho fixo (`Parlamentar[4000]` e `ResumoUF[40]`).
* **Parser CSV Robusto:** ignora `strtok` (que falha em colunas vazias `;;`) e implementa extração própria respeitando aspas duplas (imune a `;` dentro de descrições), limpeza de `\r\n` e conversão monetária do padrão brasileiro (`"150000,50"` → `150000.50`) validada via `strtod`.
* **Tratamento de Dados Reais (`S/I`):** emendas sem autor nominal individual (`Código do Autor = "S/I"`) continuam sendo contabilizadas no Resumo Geral e no Relatório por Estado, mas são filtradas do ranking individual de parlamentares para evitar distorções.
* **Ordenação e Busca Próprias:** algoritmo de ordenação com troca de structs via ponteiros (`Parlamentar *`), buscas parciais via normalização ASCII + `strstr` e uso rigoroso de `const` para proteção de leitura.
* **Reutilização de Fluxos (`FILE *`):** as funções de relatório recebem `FILE *saida`, imprimindo no terminal (`stdout`) ou gravando em arquivo `.txt` sem duplicação de código, com descarregamento explícito (`fflush`) e validação de `fopen`, `ferror`, `feof` e `fclose`.

---

## 📁 Estrutura do Repositório

```text
auditor-emendas/
├── .gitignore          # Ignora arquivos .csv pesados, executáveis e relatórios gerados
├── README.md           # Documentação do projeto
├── auditor.h           # Contrato compartilhado (#defines, structs e protótipos)
├── dados.c             # Módulo de parser CSV, leitura de arquivo e agregação em structs
├── relatorios.c        # Módulo de ordenação, buscas, formatação de tabelas e exportação .txt
└── main.c              # Entrada via linha de comando (argc/argv) e menu interativo
```

---

## 📥 Obtenção da Base de Dados

Por ultrapassar dezenas de megabytes, o arquivo CSV não é versionado no GitHub (bloqueado pelo `.gitignore`). Para executar o programa:

1. Acesse o [Portal de Dados Abertos do Portal da Transparência](https://portaldatransparencia.gov.br/download-de-dados/emendas-parlamentares).
2. Baixe o pacote **Emendas parlamentares**.
3. Extraia o arquivo **`EmendasParlamentares.csv`** diretamente para a pasta raiz deste projeto.

### Colunas mapeadas no CSV (29 colunas no total, índice base 0)

| Índice | Coluna no Arquivo | Finalidade |
| :---: | :--- | :--- |
| `3` | Código do Autor da Emenda | Identificação e filtragem de registros `"S/I"` |
| `4` | Nome do Autor da Emenda | Chave de agrupamento da struct `Parlamentar` |
| `11` | UF | Chave de agrupamento da struct `ResumoUF` |
| `23` | Valor Empenhado | Cálculo de total empenhado e média por emenda |
| `25` | Valor Pago | Cálculo de total pago e taxa de execução (%) |

---

## 🚀 Como Compilar e Executar

### Pré-requisitos
* Compilador **GCC** (Linux/macOS ou **MinGW-w64 / MSYS2** no Windows).

### 1. Clonar o repositório
```bash
git clone [https://github.com/SEU_USUARIO/auditor-emendas.git](https://github.com/SEU_USUARIO/auditor-emendas.git)
cd auditor-emendas
```

### 2. Compilar com flags estritas de verificação
```bash
gcc -Wall -Wextra -Wconversion -std=c99 main.c dados.c relatorios.c -o auditor
```

### 3. Executar passando o arquivo CSV

**Windows (PowerShell / CMD):**
```powershell
.\auditor.exe EmendasParlamentares.csv
```

## 📝 Licença

Este projeto tem finalidade exclusivamente acadêmica e educacional. Os dados utilizados são públicos e provenientes do Portal da Transparência do Governo Federal.
