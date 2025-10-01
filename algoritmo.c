#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define ARRAY_SIZE 25  // Tamanho do array para ser visualizável
#define SLEEP_TIME 100000  // Pausa em microssegundos para visualizar cada passo

// Função para exibir o array de forma visual
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("|%3d| ", arr[i]);
    }
    printf("\n");
}

// Funções Bubble Sort com exibição de passos
void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                // Exibir o array após cada troca
                printArray(arr, n);
                usleep(SLEEP_TIME);  // Pausa para visualizar o passo
            }
        }
    }
}

// Funções Quick Sort com exibição de passos
void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    int j;
    for (j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);

            // Exibir o array após cada troca
            printArray(arr, high + 1);
            usleep(SLEEP_TIME);  // Pausa para visualizar o passo
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Funções Merge Sort com exibição de passos
void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;

        // Exibir o array após cada passo de mesclagem
        printArray(arr, r + 1);
        usleep(SLEEP_TIME);  // Pausa para visualizar o passo
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Função para preencher o array com números aleatórios
void fillArrayRandom(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;  // Números entre 0 e 99 para visualização
    }
}

// Função para salvar os resultados no arquivo resultado.txt
void saveResultsToFile(double bubbleTime, double quickTime, double mergeTime) {
    FILE *file = fopen("resultado.txt", "a");  // Abre o arquivo em modo de append
    if (file == NULL) {
        printf("Erro ao abrir o arquivo resultado.txt\n");
        return;
    }
    fprintf(file, "\n\nResultados da execucao:\n");
    fprintf(file, "Bubble Sort: %f segundos\n", bubbleTime);
    fprintf(file, "Quick Sort: %f segundos\n", quickTime);
    fprintf(file, "Merge Sort: %f segundos\n", mergeTime);

    // Determina o algoritmo mais rápido
    if (bubbleTime < quickTime && bubbleTime < mergeTime) {
        fprintf(file, "Bubble Sort foi o mais rapido.\n");
        fprintf(file, "\n--------------------------------");
    } else if (quickTime < bubbleTime && quickTime < mergeTime) {
        fprintf(file, "Quick Sort foi o mais rapido.\n");
        fprintf(file, "\n--------------------------------");
    } else {
        fprintf(file, "Merge Sort foi o mais rapido.\n");
        fprintf(file, "\n--------------------------------");
	}

    fclose(file);  // Fecha o arquivo
}

// Função para ler e exibir o conteúdo do arquivo resultado.txt
void displayResultsFromFile() {
    FILE *file = fopen("resultado.txt", "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo resultado.txt\n");
        return;
    }

    char line[256];
    printf("\nConteúdo do arquivo resultado.txt:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);  // Exibe cada linha do arquivo
    }
    fclose(file);
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE], choice;
    double bubbleTime = -1, quickTime = -1, mergeTime = -1;  // Variáveis para armazenar os tempos de cada método
    int bubbleDone = 0, quickDone = 0, mergeDone = 0;  // Flags para rastrear a execução dos métodos

    while (1) {
        // Preenche o array com novos números aleatórios para cada execução
        fillArrayRandom(arr, ARRAY_SIZE);

        // Exibe o array atual no menu principal
        printf("\nArray das imagens atuais sem ordenacao:\n");
        printArray(arr, ARRAY_SIZE);

        // Menu de escolha
        printf("\nEscolha o algoritmo de ordenacao:\n");
        printf("1. Bubble Sort\n");
        printf("2. Quick Sort\n");
        printf("3. Merge Sort\n");
        printf("4. Ver Resultados\n");
        printf("5. Sair\n");
        printf("Escolha: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (!bubbleDone) {  // Executa Bubble Sort apenas se ainda não foi executado
                    clock_t start = clock();
                    bubbleSort(arr, ARRAY_SIZE);
                    clock_t end = clock();
                    bubbleTime = ((double)(end - start)) / CLOCKS_PER_SEC;
                    bubbleDone = 1;
                    printf("\nBubble Sort concluído em %f segundos\n", bubbleTime);
                } else {
                    printf("Bubble Sort ja foi executado.\n");
                }
                break;

            case 2:
                if (!quickDone) {  // Executa Quick Sort apenas se ainda não foi executado
                    clock_t start = clock();
                    quickSort(arr, 0, ARRAY_SIZE - 1);
                    clock_t end = clock();
                    quickTime = ((double)(end - start)) / CLOCKS_PER_SEC;
                    quickDone = 1;
                    printf("\nQuick Sort concluído em %f segundos\n", quickTime);
                } else {
                    printf("Quick Sort ja foi executado.\n");
                }
                break;

            case 3:
                if (!mergeDone) {  // Executa Merge Sort apenas se ainda não foi executado
                    clock_t start = clock();
                    mergeSort(arr, 0, ARRAY_SIZE - 1);
                    clock_t end = clock();
                    mergeTime = ((double)(end - start)) / CLOCKS_PER_SEC;
                    mergeDone = 1;
                    printf("\nMerge Sort concluído em %f segundos\n", mergeTime);
                } else {
                    printf("Merge Sort ja foi executado.\n");
                }
                break;

            case 4:
                if (bubbleDone && quickDone && mergeDone) {  // Salva e exibe resultados apenas se todos os métodos foram executados
                    saveResultsToFile(bubbleTime, quickTime, mergeTime);
                    printf("\nResultados salvos em resultado.txt\n");
                    displayResultsFromFile();  // Exibe o conteúdo do arquivo
                } else {
                    printf("Execute todos os metodos de ordenacao primeiro!\n");
                }
                break; // Correção: Adicionando o break aqui

            case 5:
                printf("Saindo do programa.\n");
                return 0;

            default:
                printf("Opção invalida! Tente novamente.\n");
        }

        printf("\n\n------------------PROGRAMA DE ORDENACAO--------------------\n");
    }

    return 0;
}

