# 📊 Auditor de Emendas Parlamentares (CSV)

![Linguagem](https://img.shields.io/badge/Linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Padrão](https://img.shields.io/badge/Padr%C3%A3o-C99-blue?style=for-the-badge)
![Compilador](https://img.shields.io/badge/Compilador-GCC%20%2F%20MinGW-brightgreen?style=for-the-badge)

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


| Opção | Descrição |
| :---: | :--- |
| **1** | Exibe totais de emendas válidas/descartadas, soma empenhada, soma paga, média por emenda e índice global de execução (%). |
| **2** | Ordena os parlamentares pelo maior volume financeiro empenhado e exibe o **Top 10** em tabela alinhada. |
| **3** | Ordena os parlamentares pela menor quantidade de emendas registradas e exibe o **Top 10** correspondente. |
| **4** | Filtra os dados por nome do estado (busca parcial *case-insensitive*) ou lista todos os estados digitando `TODAS`. |
| **5** | Busca parlamentares por nome completo ou parcial, ignorando diferenças entre maiúsculas e minúsculas. |
| **6** | Gera o arquivo `relatorio_auditoria.txt` com o resumo geral e os rankings consolidados. |

---

## 📝 Licença

Este projeto tem finalidade exclusivamente acadêmica e educacional. Os dados utilizados são públicos e provenientes do Portal da Transparência do Governo Federal.
