/*
Gustavo Tavernari Noronha  RA 10769664
Tiago Ribeiro de Souza     RA 10763028
Daniel Bertolino Lima      RA 10264743
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

//Funcao de troca

void trocar(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int a, int b) {
    int tempInt; 
    float tempFloat;
    
    tempInt = ids[a]; ids[a] = ids[b]; ids[b] = tempInt;
    tempInt = unidadeIds[a]; unidadeIds[a] = unidadeIds[b]; unidadeIds[b] = tempInt;
    tempInt = meses[a]; meses[a] = meses[b]; meses[b] = tempInt;
    tempInt = anos[a]; anos[a] = anos[b]; anos[b] = tempInt;
    tempFloat = consumos[a]; consumos[a] = consumos[b]; consumos[b] = tempFloat;
}

//Funcoes de carregamento

int carregarLeituras(const char nomeArquivo[], int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int max) {
    int cont = 0;
    //arquivo no modo "r" (read
    FILE *arquivo = fopen(nomeArquivo, "r");
    
    if (arquivo == NULL) return -1;//Se nao achar o arquivo da erro
    //le o 5 numeros separados por espaco
    while (cont < max && fscanf(arquivo, "%d %d %d %d %f", &ids[cont], &unidadeIds[cont], &meses[cont], &anos[cont], &consumos[cont]) == 5) {
        cont++;
    }
    //Fecha o arquivo
    fclose(arquivo);
    return cont;// Retorna quantas linhas foram lidas
}

int carregarUnidades(const char nomeArquivo[], int unidadeIds[], char descricoes[][50], int max) {
    int cont = 0;
    //Tenta abrir o arquivo
    FILE *arquivo = fopen(nomeArquivo, "r");
    
    if (arquivo == NULL) return -1;//Se nao achar o arquivo da erro
    

    while (cont < max && fscanf(arquivo, "%d;%49[^\n]", &unidadeIds[cont], descricoes[cont]) == 2) {
        cont++;// Pula para a proxima posicao dos arrays
    }

    fclose(arquivo);
    return cont;
}

//Funcoes de busca

int buscaLinear(int ids[], int n, int idProcurado) {
    int i;
    for (i = 0; i < n; i++) {
        if (ids[i] == idProcurado) return i;
    }
    return -1;
}

int buscaBinaria(int ids[], int n, int idProcurado) {
    int inicio = 0, fim = n - 1, meio;
    while (inicio <= fim) {
        meio = inicio + (fim - inicio) / 2;
        if (ids[meio] == idProcurado) return meio;
        if (ids[meio] < idProcurado) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

//Funcoes de ordenacao

void bubbleSortLeituraPorId(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (ids[j] > ids[j + 1]) {
                trocar(ids, unidadeIds, meses, anos, consumos, j, j + 1);
            }
        }
    }
}

void insertionSortLeituraPorId(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int n) {
    int i, j;
    int keyId, keyUnidade, keyMes, keyAno;
    float keyConsumo;
    
    for (i = 1; i < n; i++) {
        keyId = ids[i]; 
        keyUnidade = unidadeIds[i]; 
        keyMes = meses[i]; 
        keyAno = anos[i];
        keyConsumo = consumos[i];
        j = i - 1;

        while (j >= 0 && ids[j] > keyId) {
            ids[j + 1] = ids[j];
            unidadeIds[j + 1] = unidadeIds[j];
            meses[j + 1] = meses[j];
            anos[j + 1] = anos[j];
            consumos[j + 1] = consumos[j];
            j = j - 1;
        }
        ids[j + 1] = keyId;
        unidadeIds[j + 1] = keyUnidade;
        meses[j + 1] = keyMes;
        anos[j + 1] = keyAno;
        consumos[j + 1] = keyConsumo;
    }
}

void selectionSortLeituraPorId(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int n) {
    int i, j, minIdx;
    for (i = 0; i < n - 1; i++) {
        minIdx = i;
        for (j = i + 1; j < n; j++) {
            if (ids[j] < ids[minIdx]) minIdx = j;
        }
        if (minIdx != i) {
            trocar(ids, unidadeIds, meses, anos, consumos, i, minIdx);
        }
    }
}

int particionar(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int inicio, int fim) {
    int pivo = ids[fim];
    int i = (inicio - 1);
    int j;

    for (j = inicio; j <= fim - 1; j++) {
        if (ids[j] < pivo) {
            i++;
            trocar(ids, unidadeIds, meses, anos, consumos, i, j);
        }
    }
    trocar(ids, unidadeIds, meses, anos, consumos, i + 1, fim);
    return (i + 1);
}

void quickSortLeituraPorId(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int inicio, int fim) {
    int pi;
    if (inicio < fim) {
        pi = particionar(ids, unidadeIds, meses, anos, consumos, inicio, fim);
        quickSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, inicio, pi - 1);
        quickSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, pi + 1, fim);
    }
}

void merge(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int inicio, int meio, int fim) {
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;
    int i, j, k;

    int *L_ids = (int*)malloc(n1 * sizeof(int));
    int *R_ids = (int*)malloc(n2 * sizeof(int));
    int *L_uni = (int*)malloc(n1 * sizeof(int));
    int *R_uni = (int*)malloc(n2 * sizeof(int));
    int *L_mes = (int*)malloc(n1 * sizeof(int));
    int *R_mes = (int*)malloc(n2 * sizeof(int));
    int *L_ano = (int*)malloc(n1 * sizeof(int));
    int *R_ano = (int*)malloc(n2 * sizeof(int));
    float *L_con = (float*)malloc(n1 * sizeof(float));
    float *R_con = (float*)malloc(n2 * sizeof(float));

    for (i = 0; i < n1; i++) {
        L_ids[i] = ids[inicio + i]; L_uni[i] = unidadeIds[inicio + i];
        L_mes[i] = meses[inicio + i]; L_ano[i] = anos[inicio + i]; L_con[i] = consumos[inicio + i];
    }
    for (j = 0; j < n2; j++) {
        R_ids[j] = ids[meio + 1 + j]; R_uni[j] = unidadeIds[meio + 1 + j];
        R_mes[j] = meses[meio + 1 + j]; R_ano[j] = anos[meio + 1 + j]; R_con[j] = consumos[meio + 1 + j];
    }

    i = 0; j = 0; k = inicio;
    while (i < n1 && j < n2) {
        if (L_ids[i] <= R_ids[j]) {
            ids[k] = L_ids[i]; unidadeIds[k] = L_uni[i]; meses[k] = L_mes[i]; anos[k] = L_ano[i]; consumos[k] = L_con[i];
            i++;
        } else {
            ids[k] = R_ids[j]; unidadeIds[k] = R_uni[j]; meses[k] = R_mes[j]; anos[k] = R_ano[j]; consumos[k] = R_con[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        ids[k] = L_ids[i]; unidadeIds[k] = L_uni[i]; meses[k] = L_mes[i]; anos[k] = L_ano[i]; consumos[k] = L_con[i];
        i++; k++;
    }
    while (j < n2) {
        ids[k] = R_ids[j]; unidadeIds[k] = R_uni[j]; meses[k] = R_mes[j]; anos[k] = R_ano[j]; consumos[k] = R_con[j];
        j++; k++;
    }

    free(L_ids); free(R_ids); free(L_uni); free(R_uni); free(L_mes); free(R_mes); free(L_ano); free(R_ano); free(L_con); free(R_con);
}

void mergeSortLeituraPorId(int ids[], int unidadeIds[], int meses[], int anos[], float consumos[], int inicio, int fim) {
    int meio;
    if (inicio < fim) {
        meio = inicio + (fim - inicio) / 2;
        mergeSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, inicio, meio);
        mergeSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, meio + 1, fim);
        merge(ids, unidadeIds, meses, anos, consumos, inicio, meio, fim);
    }
}

//Funcoes de analise dos dados

float calcularConsumoUnidade(int unidadeIds[], float consumos[], int n, int unidadeId) {
    float total = 0.0;
    int i;
    for (i = 0; i < n; i++) {
        if (unidadeIds[i] == unidadeId) {
            total += consumos[i];
        }
    }
    return total;
}

float calcularConsumoPeriodo(int meses[], int anos[], float consumos[], int mesInicial, int n, int anoInicial, int mesFinal, int anoFinal) {
    float total = 0.0;
    long dataInicial = anoInicial * 12 + mesInicial;
    long dataFinal = anoFinal * 12 + mesFinal;
    long dataAtual;
    int i;

    for (i = 0; i < n; i++) {
        dataAtual = anos[i] * 12 + meses[i];
        if (dataAtual >= dataInicial && dataAtual <= dataFinal) {
            total += consumos[i];
        }
    }
    return total;
}

int encontrarUnidadeMaiorConsumo(int unidadeIds[], float consumos[], int n) {
    int idsUnicos[MAX];
    float consumoAcumulado[MAX];
    int qtdUnicos = 0;//controlar quantas unidades exclusivas
    int i, j, idx, maiorId;
    float maiorConsumo;

    if (n == 0) return -1;//Se nao houver nenhuma leitura registrada retorna -1
    
    for (i = 0; i < MAX; i++) {
        consumoAcumulado[i] = 0.0;//comeca com zero para evitar lixo de memória
    }
    //Percorre todas as leituras e agrupar os consumos por unidade
    for (i = 0; i < n; i++) {
        idx = -1;//-1 como um sinal de unidade  não encontrada
        for (j = 0; j < qtdUnicos; j++) {
            if (idsUnicos[j] == unidadeIds[i]) {
                idx = j;
                break;
            }
        }
        if (idx == -1) {
            idsUnicos[qtdUnicos] = unidadeIds[i];
            consumoAcumulado[qtdUnicos] = consumos[i];
            qtdUnicos++;
        } else {
            consumoAcumulado[idx] += consumos[i];
        }
    }

    maiorId = idsUnicos[0];
    maiorConsumo = consumoAcumulado[0];

    for (i = 1; i < qtdUnicos; i++) {
    	// Se uma das condições for verdadeira atualizamo o do maior consumo
        if (consumoAcumulado[i] > maiorConsumo || (consumoAcumulado[i] == maiorConsumo && idsUnicos[i] < maiorId)) {
            maiorConsumo = consumoAcumulado[i];
            maiorId = idsUnicos[i];
        }
    }
    //Retorna o ID
    return maiorId;
}

int main() {
    // Arrays Leituras 
    int ids[MAX], unidadeIds[MAX], meses[MAX], anos[MAX];
    float consumos[MAX];
    
    // Arrays Unidades 
    int unidadeIdsCatalogo[MAX];
    char descricoes[MAX][50];

    int qtdLeituras = carregarLeituras("leituras.txt", ids, unidadeIds, meses, anos, consumos, MAX);
    int qtdUnidades = carregarUnidades("unidades.csv", unidadeIdsCatalogo, descricoes, MAX);
    
    int opcao, ordenado = 0, algoritmoOrdenacao = 0;
    
    int i, j;
    int idProc, algoBusca, idx;
    int uniProc, encontrada;
    int mi, ai, mf, af;
    int idMaior;
    float totalPeriodo, totalMaior, totalUnidade;
    char desc[50];

    if (qtdLeituras == -1) {
        printf("Erro ao abrir o arquivo leituras.txt.\nEncerrando o programa.\n");
        return 1;
    }

    if (qtdUnidades == -1) {
        printf("Erro ao abrir o arquivo unidades.csv.\nEncerrando o programa.\n");
        return 1;
    }

    do {
        printf("\n===== SISTEMA DE ANALISE DE CONSUMO DE ENERGIA  =====\n");
        printf("1. Mostrar leituras ordenadas por ID\n");
        printf("2. Buscar leitura por ID\n");
        printf("3. Calcular consumo de uma unidade\n");
        printf("4. Calcular consumo em um periodo\n");
        printf("5. Identificar unidade com maior consumo\n");
        printf("6. Sair da aplicacao \n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                if (!ordenado) {
                    printf("Escolha o algoritmo de ordenacao:\n");
                    printf("1. Bubble Sort\n2. Insertion Sort\n3. Selection Sort\n4. Quick Sort\n5. Merge Sort\nOpcao: ");
                    scanf("%d", &algoritmoOrdenacao);
                    
                    switch (algoritmoOrdenacao) {
                        case 1: bubbleSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, qtdLeituras); break;//esses breaks servem para quando o escolhido ordenar ele nao ir para os outros
                        case 2: insertionSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, qtdLeituras); break;
                        case 3: selectionSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, qtdLeituras); break;
                        case 4: quickSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, 0, qtdLeituras - 1); break;
                        case 5: mergeSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, 0, qtdLeituras - 1); break;
                        default: 
                            printf("Opcao digitada invalida usando Bubble Sort por padrao.\n"); 
                            bubbleSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, qtdLeituras);
                    }
                    ordenado = 1;
                }

                printf("\nLeituras ordenadas por ID:\n");
                printf("ID | Unidade | Descricao                        | Mes | Ano  | Consumo (kWh)\n");
                for (i = 0; i < qtdLeituras; i++) {
                    strcpy(desc, "Desconhecida");
                    for (j = 0; j < qtdUnidades; j++) {
                        if (unidadeIds[i] == unidadeIdsCatalogo[j]) {
                            strcpy(desc, descricoes[j]);
                            break;
                        }
                    }
                    printf("%-2d | %-7d | %-32s | %-3d | %-4d | %.2f\n", ids[i], unidadeIds[i], desc, meses[i], anos[i], consumos[i]);
                }
                break;

            case 2:
                idx = -1;
                printf("Digite o ID da leitura: ");
                scanf("%d", &idProc);
                printf("Escolha o algoritmo de busca:\n1. Busca linear\n2. Busca binaria\nOpcao: ");
                scanf("%d", &algoBusca);

                if (algoBusca == 1) {
                    idx = buscaLinear(ids, qtdLeituras, idProc);
                } else if (algoBusca == 2) {
                    if (!ordenado) {
                        bubbleSortLeituraPorId(ids, unidadeIds, meses, anos, consumos, qtdLeituras);
                        ordenado = 1;
                    }
                    idx = buscaBinaria(ids, qtdLeituras, idProc);
                }

                if (idx != -1) {
                    strcpy(desc, "Desconhecida");
                    for (j = 0; j < qtdUnidades; j++) {
                        if (unidadeIds[idx] == unidadeIdsCatalogo[j]) {
                            strcpy(desc, descricoes[j]);
                            break;
                        }
                    }
                    printf("\nLeitura encontrada:\nID Leitura: %d\nUnidade: %d\nDescricao: %s\nMes: %d\nAno: %d\nConsumo: %.2f kWh\n",
                           ids[idx], unidadeIds[idx], desc, meses[idx], anos[idx], consumos[idx]);
                } else {
                    printf("\nLeitura nao encontrada.\n");
                }
                break;

            case 3:
                encontrada = 0;
                printf("Digite o ID da unidade: ");
                scanf("%d", &uniProc);

                for (j = 0; j < qtdUnidades; j++) {
                    if (unidadeIdsCatalogo[j] == uniProc) {
                        strcpy(desc, descricoes[j]);
                        encontrada = 1;
                        break;
                    }
                }

                if (encontrada) {
                    totalUnidade = calcularConsumoUnidade(unidadeIds, consumos, qtdLeituras, uniProc);
                    printf("\nConsumo da unidade:\nUnidade: %d\nDescricao: %s\nConsumo total: %.2f kWh\n", uniProc, desc, totalUnidade);
                } else {
                    printf("\nUnidade nao encontrada.\n");
                }
                break;

            case 4:
                printf("Digite o mes inicial: "); scanf("%d", &mi);
                printf("Digite o ano inicial: "); scanf("%d", &ai);
                printf("Digite o mes final: "); scanf("%d", &mf);
                printf("Digite o ano final: "); scanf("%d", &af);

                if (mi < 1 || mi > 12 || mf < 1 || mf > 12 || (ai > af) || (ai == af && mi > mf)) {
                    printf("Periodo invalido.\n");
                } else {
                    totalPeriodo = calcularConsumoPeriodo(meses, anos, consumos, mi, qtdLeituras, ai, mf, af);
                    printf("\nConsumo no periodo:\nPeriodo: %02d/%d ate %02d/%d\nConsumo total: %.2f kWh\n", mi, ai, mf, af, totalPeriodo);
                }
                break;

            case 5:
                idMaior = encontrarUnidadeMaiorConsumo(unidadeIds, consumos, qtdLeituras);
                if (idMaior != -1) {
                    totalMaior = calcularConsumoUnidade(unidadeIds, consumos, qtdLeituras, idMaior);
                    strcpy(desc, "Desconhecida");
                    for (j = 0; j < qtdUnidades; j++) {
                        if (unidadeIdsCatalogo[j] == idMaior) {
                            strcpy(desc, descricoes[j]);
                            break;
                        }
                    }
                    printf("\nUnidade com maior consumo:\nUnidade: %d\nDescricao: %s\nConsumo total: %.2f kWh\n", idMaior, desc, totalMaior);
                }
                break;

            case 6:
                printf("Encerrando o programa.\n");
                break;

            default:
                printf("Opcao invalida tente novamente.\n");
        }
    } while (opcao != 6);

    return 0;
}
