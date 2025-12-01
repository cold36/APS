#define MAXIMO_FOCOS 100000
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int id_bdq;
    char foco_id[40];
    double lat;
    double lon;
    char data_pas[20];
    time_t data;
    char pais[10];
    char estado[10];
    char municipio[30];
    char bioma[20];
} FocoIncendio;

typedef struct{
    long long comparacoes;
    long long trocas;
    double tempo;
} Estatisticas;

void mostrarFoco(FocoIncendio f) {
        printf("FocoIncendio: id_bdq=%d, foco_id=%s, lat=%.6f, lon=%.6f, data_pas=%s, pais=%s, estado=%s, municipio=%s, bioma=%s, timestamp=%ld\n", // Adicionado no final
                   f.id_bdq,
                   f.foco_id,
                   f.lat,
                   f.lon,
                   f.data_pas,
                   f.pais,
                   f.estado,
                   f.municipio,
                   f.bioma,
                   (long)f.data); // Adicionado o campo e um cast para (long) por segurança
                              }


void buscarPorMunicipio(FocoIncendio focos[], int total, const char *municipiobuscado)//parametros: array de focos, total de focos, municipio buscado(const para não modificar a string original, char* para ser string, sem o ponteiro a função receberia apenas o primeiro caractere)
{
    int encontrado = 0; //contador para saber se encontrou algum foco(sem o contador a função retornaria apenas o primeiro foco encontrado)
    for (int i = 0; i < total; i++) {
        if (strcmp(focos[i].municipio, municipiobuscado) == 0) {
            mostrarFoco(focos[i]);
            encontrado ++;
        }
    }
    if (encontrado == 0) {
        printf("Nenhum foco encontrado no município %s.\n", municipiobuscado);
    }
}

void buscarPorBioma(FocoIncendio focos[], int total, const char *biomabuscado)
{
    int encontrado = 0;
    for (int i = 0; i < total; i++) {
        if (strcmp(focos[i].bioma, biomabuscado) == 0) {
            mostrarFoco(focos[i]);
            encontrado ++;
        }
    }
    if (encontrado == 0) {
        printf("Nenhum foco encontrado no bioma %s.\n", biomabuscado);
    }
}

time_t converterStringParaData(const char *datastr) {
    struct tm tm_data = {0};
    char *resultado = NULL; // Inicializa como NULL

#ifndef _WIN32
    // 1. Tenta ler o formato COMPLETO primeiro
    resultado = strptime(datastr, "%Y-%m-%d %H:%M:%S", &tm_data);

    // 2. Se o formato completo FALHOU, tenta ler o formato SIMPLES
    if (resultado == NULL) {
        resultado = strptime(datastr, "%Y-%m-%d", &tm_data);
    }

#else
    if (sscanf(datastr, "%d-%d-%d %d:%d:%d",
               &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday,
               &tm_data.tm_hour, &tm_data.tm_min, &tm_data.tm_sec) == 6)
    {
        tm_data.tm_year -= 1900;
        tm_data.tm_mon -= 1;
        resultado = (char *)1;
    }
    // 2. Se o formato completo FALHOU, tenta ler o formato SIMPLES
    else if (sscanf(datastr, "%d-%d-%d",
                    &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday) == 3)
    {
        tm_data.tm_year -= 1900;
        tm_data.tm_mon -= 1;
        tm_data.tm_hour = 0;
        tm_data.tm_min = 0;
        tm_data.tm_sec = 0;
        resultado = (char *)1;
    }
#endif

    if (resultado != NULL) {
        tm_data.tm_isdst = -1;
        return mktime(&tm_data);
    }

    return (time_t)-1;
}


Estatisticas buscarPorPeriodo(FocoIncendio focos[], int total, const char *dataInicio, const char *dataFinal)
{
    Estatisticas metricas = {0};
    clock_t inicioBusca = clock();// Inicia a contagem do tempo
    time_t inicio = converterStringParaData(dataInicio);
    time_t fim = converterStringParaData(dataFinal);
    if (inicio == (time_t)-1 || fim == (time_t)-1) {
        printf("Formato de data inválido. Use AAAA-MM-DD.\n");
        return metricas;
    }

    fim += (24 * 60 * 60 - 1); // Ajusta para o final do dia(23:59:59) para evitar que a pesquisa exclua focos do dia final

    int encontrado = 0;
    for (int i = 0; i < total; i++) {
        metricas.comparacoes++;
        if (focos[i].data >= inicio && focos[i].data <= fim) {
            metricas.trocas++; // Contabiliza a "troca" como a ação de mostrar o foco
            mostrarFoco(focos[i]);
            encontrado++;
        }
    }
    if (encontrado == 0) {
        printf("Nenhum foco encontrado no período de %s a %s.\n", dataInicio, dataFinal);
        return metricas;
    }
    clock_t fimBusca = clock();// Finaliza a contagem do tempo
    metricas.tempo = ((double)(fimBusca - inicioBusca) / CLOCKS_PER_SEC)*1000; // tempo em milissegundos
    printf("Busca concluída em %.2f ms com %lld comparações e %lld exibições.\n", metricas.tempo, metricas.comparacoes, metricas.trocas);
    return metricas;
}

int compararFocosPorData(const void *a, const void *b) {
    const FocoIncendio *focoA = (FocoIncendio *)a;
    const FocoIncendio *focoB = (FocoIncendio *)b;
    if (focoA->data < focoB->data) return -1;
    if (focoA->data > focoB->data) return 1;
    return 0;
}

int compararFocosPorMunicipio(const void *a, const void *b) {
    const FocoIncendio *focoA = (FocoIncendio *)a;
    const FocoIncendio *focoB = (FocoIncendio *)b;
    return strcmp(focoA->municipio, focoB->municipio);
}

int compararFocosPorBioma(const void *a, const void *b) {
    const FocoIncendio *focoA = (FocoIncendio *)a;
    const FocoIncendio *focoB = (FocoIncendio *)b;
    return strcmp(focoA->bioma, focoB->bioma);
}

Estatisticas ordenacaoBubbleSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *))
    /*
    * Explicação de funcionamento Bubble Sort com a lista desordenada: [1,4,3,2]
    * O objetivo a cada passo é comparar os elementos adjacentes e trocá-los se estiverem na ordem errada.
    * Primeira passagem:
    * Passo 1: Compara o elemento na posição 0 (1) com o elemento na posição 1 (4). Como 1 < 4, nada acontece -> [1, 4, 3, 2]
    * Passo 2: Compara o elemento na posição 1 (4) com o elemento na posição 2 (3). Como 4 > 3, troca os dois -> [1, 3, 4, 2]
    * Passo 3: Compara o elemento na posição 2 (4) com o elemento na posição 3 (2). Como 4 > 2, troca os dois -> [1, 3, 2, 4]
    * Segunda passagem:
    * . . .
    * Terceira passagem:
    * . . .
    * Passo 3: Compara o elemento na posição 2 (3) com o elemento na posição 3 (4). Como 3 < 4, nada acontece -> [1, 2, 3, 4]
    * Fim: [1, 2, 3, 4] todo o array está ordenado.
    * Complexidade: O(n^2) em todos os casos, caso esteja otimizado para parar se não houver trocas na passagem, o melhor caso (lista já ordenada) pode ser O(n).
    * Vantagem: Simplicidade de implementação, facil de aprender e é estável.
    * Desvantagem: Ineficiente para arrays grandes.
    */
    {Estatisticas metricas ={0};
    clock_t inicio = clock();
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            metricas.comparacoes++;
            if (comparar(&focos[j], &focos[j + 1]) > 0) {
                FocoIncendio temp = focos[j];
                focos[j] = focos[j + 1];
                focos[j + 1] = temp;
                metricas.trocas++;
            }

        }
    }
    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC)*1000; // tempo em milissegundos
    return metricas;
}

Estatisticas ordenacaoSelectionSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *))
    /*
     * Explicação de funcionamento do Selection Sort com a lista desordenada: [5, 2, 4, 1, 3]
     * O objetivo é a cada passo, encontrar o MENOR elemento na parte desordenada do array e o colocar no início dessa parte(i), que então se torna parte da seção ordenada(do i atual até o inicio do array).
     * A barra | separa a parte já ORDENADA da parte DESORDENADA.
     * Passo 1: procura o menor em [5, 2, 4, 1, 3]. Encontra '1'. Troca o '1' com o primeiro elemento ('5').-> [1 | 2, 4, 5, 3]
     * Passo 2: procura o menor no restante [2, 4, 5, 3]. Encontra '2'. Já está na posição certa.-> [1, 2 | 4, 5, 3]
     * Passo 3: procura o menor no restante [4, 5, 3]. Encontra '3'. Troca o '3' com o primeiro ('4').-> [1, 2, 3 | 5, 4]
     * Passo 4: procura o menor no restante [5, 4]. Encontra '4'. Troca o '4' com o primeiro ('5').-> [1, 2, 3, 4 | 5]
     * Fim: [1, 2, 3, 4, 5] todo o array está ordenado.
     * Complexidade: O(n^2) em todos os casos.
     * Vantagem: Simplicidade de implementação, faz poucas trocas no máximo n-1 trocas.
     * Desvantagem: Ineficiente em listas grandes e é um algoritmo instável (não preserva a ordem de elementos iguais).
    */
    {Estatisticas metricas = {0};
    clock_t inicio = clock();
    for (int i = 0; i < total - 1; i++)
    {
        int menorIndice = i;
        for (int j = i + 1; j < total; j++) {
            metricas.comparacoes++;
            if (comparar(&focos[j], &focos[menorIndice]) < 0) {
                menorIndice = j;
            }
        }
        if (menorIndice != i) {
            metricas.trocas++;
            FocoIncendio temp = focos[i];
            focos[i] = focos[menorIndice];
            focos[menorIndice] = temp;
        }
    }
    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC)*1000; // tempo em milissegundos
    printf("SelectionSort completed in %.2f ms with %lld comparisons and %lld swaps.\n", metricas.tempo, metricas.comparacoes, metricas.trocas);
    return metricas;
}

Estatisticas ordenacaoInsertionSort(FocoIncendio focos[],int total, int (*comparar)(const void *, const void *))
    /*
    * Explicação de funcionamento do Insertion Sort com a lista desordenada: [5, 2, 4, 1, 3]
    * O objetivo é construir a seção ordenada do array um elemento de cada vez, inserindo cada novo elemento na posição correta dentro da seção ordenada.
    * A barra | separa a parte já ORDENADA da parte DESORDENADA.
    * Passo 1: A seção [5] já está ordenada.-> [5 | 2, 4, 1, 3]
    * Passo 2: Pega o '2'. Como 2 < 5, desloca o '5' para a direita e insere o '2' no início.-> [2, 5 | 4, 1, 3]
    * Passo 3: Pega o '4'. Compara com '5', desloca o '5'. Compara com '2', para. Insere o '4' no espaço.-> [2, 4, 5 | 1, 3]
    * Passo 4: Pega o '1'. Desloca '5', '4' e '2' para a direita. Insere o '1' no início.-> [1, 2, 4, 5 | 3]
    * Passo 5: Pega o '3'. Desloca '5' e '4'. Compara com '2', para. Insere o '3' no espaço.-> [1, 2, 3, 4, 5 |]
    * Fim: [1, 2, 3, 4, 5] todo o array está ordenado.
    * Complexidade: O(n^2) no pior caso (lista inversamente ordenada) e O(n) no melhor caso (lista já ordenada).
    * Vantagem: Eficiente para listas pequenas ou quase ordenadas, é estável (preserva a ordem de elementos iguais).
    * Desvantagem: Ineficiente para listas grandes.
    */
    {Estatisticas metricas = {0};
    clock_t inicio = clock();

    for (int indice = 1; indice < total; indice++) {
        FocoIncendio chave = focos[indice];
        int j = indice - 1;

        while (j >= 0 && comparar(&focos[j], &chave) > 0) {
            metricas.comparacoes++;
            focos[j + 1] = focos[j];
            j--;
            metricas.trocas++;
        }
        if (j >= 0) metricas.comparacoes++;
        focos[j + 1] = chave;
    }
    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC)* 1000;
    return metricas;
}

Estatisticas ordenacaoShellSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *))
    /*
    * Explicação de funcionamento do Shell Sort com a lista desordenada: [5, 2, 4, 1, 3]
    * O objetivo é melhorar a eficiência do Insertion Sort permitindo a troca de elementos distantes.
    * A ideia é dividir o array em subarrays menores usando um intervalo, ordená-los usando Insertion Sort, e então reduzir o tamanho do intervalo até que o array inteiro esteja ordenado.
    * Usa a sequência de intervalos de Knuth: h = 3*h + 1.
    * --- PASSE 1 (h = 4) ---
    * A única comparação é entre o 1º elemento (índice 0) e o 5º (índice 4).
    * - Compara '3' (índice 4) com '5' (índice 0). Como 3 < 5, eles são trocados.
    * - Resultado após passe h=4: [3, 2, 4, 1, 5]
    * --- PASSE 2 (h = 1) ---
    * Agora, um Insertion Sort normal é executado na lista "mais organizada".
    * - Pega o '2', insere antes do '3': [2, 3, 4, 1, 5]
    * - Pega o '4', já está no lugar.
    * - Pega o '1', insere no início:  [1, 2, 3, 4, 5]
    * - Pega o '5', já está no lugar.
    * Fim: [1, 2, 3, 4, 5] todo o array está ordenado.
    * Complexidade: O(n log^2 n).
    * Vantagem: Mais eficiente que Insertion Sort pois é apenas uma variação otimizada, reduz o número de deslocamentos pois traz elementos mais distantes para mais perto.
    * Desvantagem: A escolha do intervalo pode afetar significativamente o desempenho, e não é estável.
    */
    {Estatisticas metricas = {0};
    clock_t inicio = clock();

    int h = 1;
    while (h < total / 3) {
        h = 3 * h + 1;
    }

    while (h > 0) {
        for (int i = h; i < total; i++) {
            FocoIncendio temp = focos[i];
            int j = i;

            while (j >= h) {
                metricas.comparacoes++;
                if (comparar(&temp, &focos[j - h]) < 0) {
                    focos[j] = focos[j - h];
                    j -= h;
                    metricas.trocas++;
                } else {
                    break;
                }
            }
            focos[j] = temp;
        }

        h = h / 3;
    }

    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000; // tempo em ms
    return metricas;
}

//bogosort
int estaOrdenado(FocoIncendio arr[], int n, int (*comparar)(const void *, const void *), Estatisticas *metricas) {
    for (int i = 0; i < n - 1; i++) {
        metricas->comparacoes++;
        if (comparar(&arr[i], &arr[i + 1]) > 0) {
            return 0; // Não está ordenado
        }
    }
    return 1; // Está ordenado
}

void embaralhar(FocoIncendio arr[], int n, Estatisticas *metricas) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        FocoIncendio temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
        metricas->trocas++;
    }
}

Estatisticas ordenacaoBogoSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *))
    /*
    * Explicação de funcionamento do Bogo Sort.
    * O Bogo Sort é um algoritmo de ordenação altamente ineficiente mas pode ser o mais eficiente com sorte.
    * O algoritmo funciona embaralhando repetidamente o array até que ele esteja ordenado.
    * Passo 1: Embaralha o array aleatoriamente e verifica se está ordenado se estiver, termina. se não, repete o processo até que esteja ordenado.
    * complexidade: O((n-1) * n!) caso medio, O(n-1) no melhor caso quando o array é ordenado em 1 passo e O(infinito) no pior caso.
    * Vantagem: Extremamente simples de implementar.
    * Desvantagem: Extremamente ineficiente para arrays grandes, não é prático para uso real.
    */
    {Estatisticas metricas = {0};
    clock_t inicio = clock();

    while (!estaOrdenado(focos, total, comparar, &metricas)) {
        embaralhar(focos, total, &metricas);
    }

    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000; // tempo em ms
    return metricas;
}
//fim bogosort


void merge(FocoIncendio focos[], int esquerda, int meio, int direita, int (*comparar)(const void *, const void *), Estatisticas *metricas) {
    int n1 = meio - esquerda + 1;
    int n2 = direita - meio;

    FocoIncendio *L = malloc(n1 * sizeof(FocoIncendio));
    FocoIncendio *R = malloc(n2 * sizeof(FocoIncendio));

    if (L == NULL || R == NULL) {
        printf("Erro ao alocar memoria para arrays temporarios.\n");
        free(L);
        free(R);
        return;
    }

    for (int i = 0; i < n1; i++) {
        L[i] = focos[esquerda + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = focos[meio + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = esquerda;

    while (i < n1 && j < n2) {
        metricas->comparacoes++;
        if (comparar(&L[i], &R[j]) <= 0) {
            focos[k] = L[i];
            i++;
        } else {
            focos[k] = R[j];
            j++;
        }
        k++;
        metricas->trocas++;
    }

    while (i < n1) {
        focos[k] = L[i];
        i++;
        k++;
        metricas->trocas++;
    }

    while (j < n2) {
        focos[k] = R[j];
        j++;
        k++;
        metricas->trocas++;
    }

    free(L);
    free(R);
}

void mergeSort(FocoIncendio focos[], int esquerda, int direita, int (*comparar)(const void *, const void *), Estatisticas *metricas) {
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        mergeSort(focos, esquerda, meio, comparar, metricas);
        mergeSort(focos, meio + 1, direita, comparar, metricas);

        merge(focos, esquerda, meio, direita, comparar, metricas);
    }
}

Estatisticas ordenacaoMergeSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *)) {
    Estatisticas metricas = {0};
    clock_t inicio = clock();
    mergeSort(focos, 0, total - 1, comparar, &metricas);
    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000; // tempo em ms
    return metricas;
}

int partition(FocoIncendio focos[], int esquerda, int direita, int (*comparar)(const void *, const void *), Estatisticas *metricas) {
    FocoIncendio pivo = focos[direita];
    int i = esquerda - 1;

    for (int j = esquerda; j < direita; j++) {
        metricas->comparacoes++;
        if (comparar(&focos[j], &pivo) <= 0) {
            i++;
            FocoIncendio temp = focos[i];
            focos[i] = focos[j];
            focos[j] = temp;
            metricas->trocas++;
        }
    }
    FocoIncendio temp = focos[i + 1];
    focos[i + 1] = focos[direita];
    focos[direita] = temp;
    metricas->trocas++;
    return i + 1;
}

void quickSort(FocoIncendio focos[], int esquerda, int direita, int (*comparar)(const void *, const void *), Estatisticas *metricas) {
    if (esquerda < direita) {
        int pivoIndex = partition(focos, esquerda, direita, comparar, metricas);
        quickSort(focos, esquerda, pivoIndex - 1, comparar, metricas);
        quickSort(focos, pivoIndex + 1, direita, comparar, metricas);
    }
}

Estatisticas ordenacaoQuickSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *)) {
    Estatisticas metricas = {0};
    clock_t inicio = clock();
    quickSort(focos, 0, total - 1, comparar, &metricas);
    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000; // tempo em ms
    return metricas;
}

void heapify(FocoIncendio focos[], int n, int i, int (*comparar)(const void *, const void *), Estatisticas *metricas) {
    int maior = i;
    int esquerda = 2 * i + 1;
    int direita = 2 * i + 2;

    if (esquerda < n) {
        metricas->comparacoes++;
        if (comparar(&focos[esquerda], &focos[maior]) > 0) {
            maior = esquerda;
        }
    }

    if (direita < n) {
        metricas->comparacoes++;
        if (comparar(&focos[direita], &focos[maior]) > 0) {
            maior = direita;
        }
    }

    if (maior != i) {
        FocoIncendio temp = focos[i];
        focos[i] = focos[maior];
        focos[maior] = temp;
        metricas->trocas++;
        heapify(focos, n, maior, comparar, metricas);
    }
}

Estatisticas ordenacaoHeapSort(FocoIncendio focos[], int total, int (*comparar)(const void *, const void *)) {
    Estatisticas metricas = {0};
    clock_t inicio = clock();

    for (int i = total / 2 - 1; i >= 0; i--) {
        heapify(focos, total, i, comparar, &metricas);
    }

    for (int i = total - 1; i > 0; i--) {
        FocoIncendio temp = focos[0];
        focos[0] = focos[i];
        focos[i] = temp;
        metricas.trocas++;
        heapify(focos, i, 0, comparar, &metricas);
    }

    clock_t fim = clock();
    metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000; // tempo em ms
    return metricas;
}

void ordenarFocos(FocoIncendio focos[], int total, const char *criterio, const char *algoritmo) {

    int (*funcaoDeComparacao)(const void *, const void *); // Ponteiro para guardar a função escolhida


    if (strcmp(criterio, "Data") == 0) {
        funcaoDeComparacao = compararFocosPorData;
    } else if (strcmp(criterio, "Municipio") == 0) {
        funcaoDeComparacao = compararFocosPorMunicipio;
    } else if (strcmp(criterio, "Bioma") == 0) //não ordena nada pois so existe o bioma amazonia porem mostra algoritmos estaveis
    {funcaoDeComparacao = compararFocosPorBioma;
    } else {
        printf("Criterio de ordenacao '%s' invalido. Use 'Data', 'Municipio' ou 'Bioma'.\n", criterio);
        return; // Aborta a função se o critério for inválido
    }

    FocoIncendio *focosCopia = malloc(total * sizeof(FocoIncendio));
    if (focosCopia == NULL) {
        printf("Erro ao alocar memória para a cópia dos focos.\n");
        return;
    }
    memcpy(focosCopia, focos, total * sizeof(FocoIncendio));

    Estatisticas stats = {0};
    int algoritmoValido = 1;

    printf("\n--- Testando o algoritmo: %s com criterio: %s ---\n", algoritmo, criterio);
    printf("Ordenando %d focos...\n", total);

    if (strcmp(algoritmo, "BubbleSort") == 0) {
        stats = ordenacaoBubbleSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "SelectionSort") == 0) {
        stats = ordenacaoSelectionSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "InsertionSort") == 0) {
        stats = ordenacaoInsertionSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "ShellSort") == 0) {
        stats = ordenacaoShellSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "BogoSort") == 0) {
        stats = ordenacaoBogoSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "MergeSort") == 0) {
        stats = ordenacaoMergeSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "QuickSort") == 0) {
        stats = ordenacaoQuickSort(focosCopia, total, funcaoDeComparacao);
    } else if (strcmp(algoritmo, "HeapSort") == 0) {
        stats = ordenacaoHeapSort(focosCopia, total, funcaoDeComparacao);
    } else {
        printf("Algoritmo de ordenacao desconhecido: %s\n", algoritmo);
        algoritmoValido = 0;
    }

    if (algoritmoValido) {
        printf("Ordenacao %s por %s concluida:\n", algoritmo, criterio);
        printf("  - Tempo gasto: %.2f ms\n", stats.tempo);
        printf("  - Comparacoes: %lld\n", stats.comparacoes);
        printf("  - Trocas:      %lld\n", stats.trocas);
    }

    free(focosCopia);
}

FocoIncendio focos[MAXIMO_FOCOS]; // array para armazenar os focos (fora da main para não causar stack overflow)

int lerArquivo(FocoIncendio focos[], int maxFocos, const char *anoArquivo) {
    char nomeArquivo[100];
    snprintf(nomeArquivo, sizeof(nomeArquivo), "focos_br_pa_ref_%s.csv", anoArquivo); // Formata o nome do arquivo com o ano fornecido
    FILE *arquivo = fopen(nomeArquivo, "r");// Abre o arquivo para leitura
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo\n");
        return 0;
    }

    char linha[512];
    fgets(linha, sizeof(linha), arquivo); // descarta o cabeçalho

    int count = 0;

    while (fgets(linha, sizeof(linha), arquivo) != NULL && count < maxFocos) {
        FocoIncendio novoFoco = {0};

        linha[strcspn(linha, "\n")] = '\0'; // remove o caractere de nova linha

        int lidos = sscanf(linha, "%d ,%39[^,],%lf ,%lf ,%19[^,],%19[^,],%19[^,],%29[^,],%19[^\n]",
                        &novoFoco.id_bdq,
                        novoFoco.foco_id,
                        &novoFoco.lat,
                        &novoFoco.lon,
                        novoFoco.data_pas,
                        novoFoco.pais,
                        novoFoco.estado,
                        novoFoco.municipio,
                        novoFoco.bioma);

        if (lidos == 9) {
            struct tm tm_data = {0};
            int data_valida = 0;

#ifndef _WIN32
            if (strptime(novoFoco.data_pas, "%Y-%m-%d %H:%M:%S", &tm_data) != NULL) {
                data_valida = 1;
            }
#else // Se FOR Windows
            if (sscanf(novoFoco.data_pas, "%d-%d-%d %d:%d:%d",
                       &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday,
                       &tm_data.tm_hour, &tm_data.tm_min, &tm_data.tm_sec) == 6)
            {
                tm_data.tm_year -= 1900;
                tm_data.tm_mon -= 1;
                data_valida = 1;
            }
#endif

            if (data_valida) {
                tm_data.tm_isdst = -1;
                novoFoco.data = mktime(&tm_data);
            } else {
                printf("Alerta: Formato de data invalido na linha %d: '%s'. Usando timestamp 0.\n", count + 2, novoFoco.data_pas);
                novoFoco.data = 0;
            }
            focos[count] = novoFoco;
            count++;
        } else {
            printf("Linha ignorada (campos lidos = %d): %s\n", lidos, linha);
        }

    }

    //mostrarFoco(focos[0]); // Exibe o primeiro foco lido para verificação se necessario
    fclose(arquivo);
    return count; // Retorna o número de focos lidos

}

void menu(FocoIncendio focos[], int total) {
    int opcao;
    char bufferopcao[10];

    do{
        printf("Menu de opções:\n");
        printf("1. Buscar por município\n");
        printf("2. Buscar por bioma\n");
        printf("3. Buscar por período\n");
        printf("4. Testar tipo de ordenação\n");
        printf("5. Voltar\n");
        if(!fgets(bufferopcao, 10, stdin)) {
            printf("Erro na leitura da entrada.\n");
            continue;
        }
        opcao = atoi(bufferopcao);
        switch(opcao) {
            case 1:
                {
                    do {
                        char municipiobuscado[30];
                        printf("Digite o nome do município em maiusculo (ou 'sair' para voltar): ");
                        if (!fgets(municipiobuscado, sizeof(municipiobuscado), stdin)) {
                            printf("Erro na leitura da entrada.\n");
                            continue;
                        }
                        municipiobuscado[strcspn(municipiobuscado, "\n")] = 0; // Remove newline
                        if (strcmp(municipiobuscado, "sair") == 0) {
                            break;
                        }
                        buscarPorMunicipio(focos, total, municipiobuscado);
                    } while (1);
                }
                break;
            case 2:
                {
                    do {
                        char biomabuscado[20];
                        printf("Digite o nome do bioma (ou 'sair' para voltar): ");
                        if (!fgets(biomabuscado, sizeof(biomabuscado), stdin)) {
                            printf("Erro na leitura da entrada.\n");
                            continue;
                        }
                        biomabuscado[strcspn(biomabuscado, "\n")] = 0; // Remove newline
                        if (strcmp(biomabuscado, "sair") == 0) {
                            break;
                        }
                        buscarPorBioma(focos, total, biomabuscado);
                    } while (1);
                }
                break;
            case 3:
                {
                    char dataInicio[20];
                    char dataFinal[20];
                    printf("Digite a data de início (AAAA-MM-DD): ");
                    if (!fgets(dataInicio, sizeof(dataInicio), stdin)) {
                        printf("Erro na leitura da entrada.\n");
                        continue;
                    }
                    dataInicio[strcspn(dataInicio, "\n")] = 0; // Remove newline
                    printf("Digite a data de fim (AAAA-MM-DD): ");
                    if (!fgets(dataFinal, sizeof(dataFinal), stdin)) {
                        printf("Erro na leitura da entrada.\n");
                        continue;
                    }
                    dataFinal[strcspn(dataFinal, "\n")] = 0; // Remove newline
                    buscarPorPeriodo(focos, total, dataInicio, dataFinal);
                }
                break;
            case 4: {
                char bufferAlgoritmo[30];
                char bufferCriterio[30];

                printf("--- Analise de Algoritmos de Ordenacao ---\n");
                printf("Algoritmos disponiveis: BubbleSort, SelectionSort, InsertionSort,BogoSort,ShellSort,MergeSort, QuickSort e HeapSort\n");
                printf("Digite o nome do algoritmo (ou 'sair' para voltar): ");

                if (!fgets(bufferAlgoritmo, sizeof(bufferAlgoritmo), stdin)) break; // Sai em caso de erro
                bufferAlgoritmo[strcspn(bufferAlgoritmo, "\n")] = 0;

                // Se o usuário não digitou 'sair', pede o critério
                if (strcmp(bufferAlgoritmo, "sair") != 0) {
                    printf("Criterios disponiveis: Data, Municipio, Bioma\n");
                    printf("Digite o criterio de ordenacao: ");
                    if (!fgets(bufferCriterio, sizeof(bufferCriterio), stdin)) break;
                    bufferCriterio[strcspn(bufferCriterio, "\n")] = 0;

                    // Chama a função gerenciadora UMA VEZ com as duas escolhas
                    ordenarFocos(focos, total, bufferCriterio, bufferAlgoritmo);
                }
                break;
            }

            case 5:
                printf("Voltando a seleção de ano...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 5);
}

int main() {
    srand(time(NULL)); // Inicializa o gerador de números aleatórios para o BogoSort
    int totalFocos;
    int opcaoprincipal;
    char bufferopcaoprincipal[10];

    do{
        printf("1. Selecionar ano do arquivo\n");
        printf("2. Sair\n");
        printf("Escolha uma opção: ");

        if (!fgets(bufferopcaoprincipal, 10, stdin)) {
            printf("Erro na leitura da entrada.\n");
            continue;
        }
        opcaoprincipal = atoi(bufferopcaoprincipal);

        switch (opcaoprincipal)
            {
            case 1:
                {
                    int ano;
                    char bufferano[10];
                    do{
                        printf("Digite o ano do arquivo (2003-2024): ");
                        if (!fgets(bufferano, 10, stdin)) {
                            printf("Erro na leitura da entrada.\n");
                            continue;
                        }
                        ano = atoi(bufferano);
                        bufferano[strcspn(bufferano, "\n")] = 0; // Remove newline
                    } while (ano < 2003 || ano > 2024);

                    totalFocos = lerArquivo(focos, MAXIMO_FOCOS, bufferano);

                    if (totalFocos > 0) {
                        printf("Arquivo do ano %d carregado com %d focos.\n", ano, totalFocos);
                        menu(focos, totalFocos);
                    } else {
                        printf("Nenhum foco carregado para o ano %d.\n", ano);
                    }
                    break;
                }
            case 2:
                printf("Saindo do programa...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
            }

    }while (opcaoprincipal != 2);




    return 0;
}