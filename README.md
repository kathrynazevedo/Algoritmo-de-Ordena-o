# 👩‍💻 Programa de Ordenação em C

Este projeto foi desenvolvido na disciplina de **Estrutura de Dados** no 4º semestre do curso de Ciência da Computação.  

O objetivo é implementar e comparar diferentes algoritmos de ordenação:

- 🟢 **Bubble Sort**
- 🔵 **Quick Sort**
- 🟣 **Merge Sort**

 exibindo seus passos de execução e medindo seus tempos de processamento.


---

## 🛠 Funcionalidades

- Geração de um **array de números aleatórios**. (o tamanho pode ser mudado no código)
- Execução dos algoritmos:
  - **Bubble Sort**
  - **Quick Sort**
  - **Merge Sort**
- **Exibição visual** do array após cada passo relevante da ordenação.
- **Cálculo e comparação dos tempos de execução** de cada algoritmo.
- Armazenamento dos resultados em um arquivo `resultado.txt`.
- Menu interativo para facilitar a navegação do usuário.

---

## 📂 Estrutura do Código

- `printArray()` → Exibe o array formatado.  
- `bubbleSort()` → Implementação do Bubble Sort com exibição de passos.  
- `quickSort()` + `partition()` → Implementação do Quick Sort.  
- `mergeSort()` + `merge()` → Implementação do Merge Sort.  
- `fillArrayRandom()` → Preenche o array com valores aleatórios.  
- `saveResultsToFile()` → Salva os resultados em `resultado.txt`.  
- `displayResultsFromFile()` → Exibe o conteúdo salvo do arquivo.  
- `main()` → Contém o menu principal e organiza a execução do programa.

---

## 🖥️ Como Executar

1. Compile o programa:
   ```bash
   algoritmo.c
   ````

2. Siga as opções do menu interativo:
  ```bash
 
1 → Executa Bubble Sort
2 → Executa Quick Sort
3 → Executa Merge Sort
4 → Mostra e salva os resultados
5 → Sair do programa

  ````
## 📊 Exemplo de Saída

### Exibição passo a passo do array sendo ordenado.

↬ Tempos aproximados de execução, como:
  ```bash
  
Bubble Sort concluído em 0.002341 segundos
Quick Sort concluído em 0.000425 segundos
Merge Sort concluído em 0.000612 segundos
 ````

↬ No arquivo resultado.txt, o programa registra:
 ```bash
Resultados da execucao:
Bubble Sort: 0.002341 segundos
Quick Sort: 0.000425 segundos
Merge Sort: 0.000612 segundos
Quick Sort foi o mais rapido.
```` 
## ✨ Objetivo Educacional

### Este programa permite:

↬ Compreender o funcionamento interno dos principais algoritmos de ordenação.

↬ Comparar a eficiência em termos de tempo de execução.

↬ Visualizar passo a passo como os dados são organizados em cada algoritmo.

## 🙋🏻‍♀️ Autoria

Projetos desenvolvidos por **Kathryn Azevedo** durante estudos de Estruturas de Dados em C.
