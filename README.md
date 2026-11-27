# Manipulação de Arrays Estáticos em C: Inserção e Exclusão

Este repositório contém implementações práticas em linguagem **C** demonstrando operações fundamentais de manipulação de estruturas de dados lineares estáticas (arrays/vetores), com foco em gerenciamento manual de índices e deslocamento de elementos em memória contígua.

##  Visão Geral

Em vetores estáticos de tamanho fixo, a inserção e a remoção de elementos em posições intermediárias exigem a realocação lógica dos itens adjacentes para preservar a contiguidade dos dados e o controle do tamanho lógico (`total`) em relação à capacidade física alocada[cite: 1, 2].

---

##  Operações Implementadas

### 1. Inserção em Posição Específica (`insercao.c`)
Realiza a inclusão de um novo elemento (`99`) em um índice arbitrário (`posicao = 2`) de um vetor parcialmente preenchido (`capacidade = 10`, `total = 4`)[cite: 1].

* **Mecanismo:** Iteração reversa (*right-shift*) partindo do índice `total` até `posicao + 1`, deslocando cada elemento uma posição à direita (`numeros[i] = numeros[i - 1]`) para evitar sobrescrita de dados antes da atribuição do novo valor e do incremento do contador lógico[cite: 1].
* **Complexidade Temporal:**
  * **Melhor caso:** $O(1)$ — inserção no final lógico do vetor (`posicao == total`).
  * **Caso médio / Pior caso:** $O(n)$ — deslocamento linear de até $n$ elementos (ex.: inserção no índice `0`).
* **Complexidade Espacial:** $O(1)$ — operação realizada *in-place*, sem alocação de memória auxiliar.

### 2. Exclusão por Índice (`exclusao.c`)
Executa a remoção lógica de um elemento armazenado em um índice específico (`posicao_para_apagar = 2`) de um vetor contendo 5 elementos válidos[cite: 2].

* **Mecanismo:** Iteração progressiva (*left-shift*) a partir de `posicao_para_apagar` até `total - 2`, sobrescrevendo o elemento removido com os valores subsequentes (`numeros[i] = numeros[i + 1]`) e decrementando a variável de controle `total`[cite: 2].
* **Complexidade Temporal:**
  * **Melhor caso:** $O(1)$ — remoção do último elemento lógico (`posicao_para_apagar == total - 1`).
  * **Caso médio / Pior caso:** $O(n)$ — deslocamento linear de até $n - 1$ elementos à esquerda.
* **Complexidade Espacial:** $O(1)$ — operação executada *in-place*.

---

## Como Compilar e Executar

Certifique-se de ter um compilador C instalado (como `gcc` ou `clang`).

```bash
# Compilar o algoritmo de inserção
gcc insercao.c -o insercao
./insercao

# Compilar o algoritmo de exclusão
gcc exclusao.c -o exclusao
./exclusao
