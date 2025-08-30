#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "arvorebin.h"
#include "arvoreb.h"
#include "asi.h"
#include "arvorebest.h"

#include "funcoes.h"

#define NUM 10000

void acessoSequencial(Resultados *, FILE *arq, TipoRegistro *indice, int tam, int situacao, int chave);
void arvoreBinaria(Resultados *resultados, FILE *arvore, int quantidade, int chave);
void arvoreB(Resultados *resultados, FILE *arquivo, TipoApontador Arvore, int quantidade, int situacao, int chave);
void arvoreBest(Resultados *resultados, FILE *arquivo, TipoAp Arvore, int quantidade, int situacao, int chave);

void gerador(int quantidade, int situacao);

int main(int argc, char *argv[])
{
    if (argc < 5 || argc > 6)
    {
        printf(RED("\nQuantidade de Argumentos Inválida\n"));
        printf("\t./nome_executavel <metodo> <quantidade_de_itens> <situacao> <chave> [-a] ou [-p]\n");
        return 0;
    }

    int metodo = atoi(argv[1]);
    int quantidade = atoi(argv[2]);
    int situacao = atoi(argv[3]);
    int chave = atoi(argv[4]);
    bool p = false;

    // Verifica se o argumento -a ou o -p foi passado como argumento
    char chaveArgumento[10] = "";
    strcpy(chaveArgumento, argv[4]);

    if (argc == 6)
    {
        if ((strcmp(argv[5], "-P") == 0 || strcmp(argv[5], "-p") == 0))
        {
            p = true;
        }
    }

    // Validação dos inputs
    if (!inputsValidados(metodo, quantidade, situacao))
    {
        return 0;
    }

    gerador(quantidade, situacao);

    Resultados resultados[20];
    memset(resultados, 0, sizeof(resultados));

    // COMEÇA O PRE PROCESSAMENTO

    resultados->tempoPreProcessamento[0] = clock();

    FILE *arq = fopen("teste.bin", "rb");

    int chaves[20];
    int numPesquisa = 0;

    // ASI
    TipoRegistro *indice;
    int tam = 0;

    // ABP
    FILE *arvore;

    // Arvore B
    TipoApontador Arvore;

    // Arvore B*
    TipoAp ArvoreBest;

    // PRÉ - PROCESSAMENTO

    if (p)
    {
        imprimirChavesArquivo("teste.bin", quantidade);
    }

    switch (metodo)
    {
    case 1:

        indice = malloc(MAXTABELA * sizeof(TipoRegistro));

        // cria o índice com as chaves dos itens
        tam = geraIndice(resultados, arq, indice);

        resultados->tempoPreProcessamento[1] = clock();

        break;

    case 2:

        arvore = constroiArvore(resultados, arq); // constroi a arvore no arquivo binario

        fseek(arvore, 0, SEEK_SET); // posiciona o cursor no inicio do arquivo depois da construcao

        resultados->tempoPreProcessamento[1] = clock();

        break;

    case 3:

        Arvore = NULL;

        CriaArvore(resultados, arq, quantidade, &Arvore);

        resultados->tempoPreProcessamento[1] = clock();

        break;

    case 4:

        ArvoreBest = NULL;

        CriaArvoreBest(resultados, arq, quantidade, &ArvoreBest);

        resultados->tempoPreProcessamento[1] = clock();

        break;

    default:
        printf("\nMetodo Invalido\n");
    }

    // PESQUISA

    if (strcmp(chaveArgumento, "-a") != 0)
    {
        chaves[0] = chave;
        numPesquisa = 1;
    }
    else
    {

        // Pesquisa automática para 20 chaves
        int i;

        // Gera 20 chaves aleatórias
        if (gerarNumerosAleatorios("teste.bin", quantidade, resultados))
        {
            for (i = 0; i < 20; i++)
            {
                chaves[i] = resultados[i].pesquisar.Chave;
            }
        }
        else
        {
            printf("Erro ao gerar chaves aleatorias\n");
            return 0;
        }

        numPesquisa = 20;

        printf("\nRealizando pesquisa automática para 20 chaves:\n");
    }

    for (int i = 0; i < numPesquisa; i++)
    {

        switch (metodo)
        {
        case 1:

            acessoSequencial(&resultados[i], arq, indice, tam, situacao, chaves[i]);
            break;

        case 2:

            resultados->tempoPesquisa[0] = clock();
            arvoreBinaria(&resultados[i], arvore, quantidade, chaves[i]);
            resultados->tempoPesquisa[1] = clock();

            break;

        case 3:

            arvoreB(&resultados[i], arq, Arvore, quantidade, situacao, chaves[i]);

            break;

        case 4:
            arvoreBest(&resultados[i], arq, ArvoreBest, quantidade, situacao, chaves[i]);

            break;

        default:
            printf("\nMetodo Invalido\n");
        }

        calcularTempo(&(resultados[i]));
    }

    imprimirResultados(resultados, numPesquisa);

    // LIBERAÇÃO DE MEMÓRIA
    switch (metodo)
    {
    case 1:
        free(indice);
        break;
    case 2:
        fclose(arvore);
        break;
    case 3:
        liberarArvoreB(Arvore);
        break;
    case 4:
        LiberaArvoreBest(&ArvoreBest);
        break;
    default:
        printf("\nMetodo Invalido\n");
    }

    fclose(arq);

    return 0;
}

void acessoSequencial(Resultados *resultados, FILE *arq, TipoRegistro *indice, int tam, int situacao, int chave)
{
    TipoRegistro item;

    item.Chave = chave; // passa a chave a ser pesquisada para 'item' para ser passado por parametro

    resultados->tempoPesquisa[0] = clock();

    if (pesquisa(resultados, indice, tam, &item, arq, situacao))
    {
        printf("\nChave encontrada com sucesso!\nChave: %d\nDado 1: %ld\nDado 2: %s\n", item.Chave, item.Dado1, item.Dado2);
    }
    else
        printf("\nChave nao encontrada!");

    resultados->tempoPesquisa[1] = clock();
}

void arvoreBinaria(Resultados *resultados, FILE *arvore, int quantidade, int chave)
{
    Nodo pagina[ITENSPAGINA];
    Nodo aux;
    TipoRegistro item;

    int posRet = 0, desloc; // posRet = Posicao Retornada pela funcao de pesquisa

    item.Chave = chave;

    fseek(arvore, 0, SEEK_SET);

    for (int i = 0; i < quantidade / ITENSPAGINA; i++)
    {
        resultados->pesquisa.transferencias += 1;

        fread(&pagina, sizeof(pagina), 1, arvore);

        aux = pagina[posRet]; // posicao do vetor que sera pesquisada de acordo com o retorno da pesquisa

        if (pesquisaItem(resultados, &item, pagina, aux, &posRet))
        {
            printf("\nChave encontrada!\nChave: %d\nDado 1: %ld\nDado 2: %s\n", item.Chave, item.Dado1, item.Dado2);
            return;
        }

        desloc = posRet / ITENSPAGINA * sizeof(pagina); // numero da pagina onde se encontra o filho - caso o item nao esteja na primeira pagina

        posRet = posRet % ITENSPAGINA; // posicao do item no vetor

        fseek(arvore, desloc, SEEK_SET);
    }

    printf("\nChave nao encontrada!");
}

void arvoreB(Resultados *resultados, FILE *arquivo, TipoApontador Arvore, int quantidade, int situacao, int chave)
{
    TipoRegistro registro;

    resultados->tempoPesquisa[0] = clock();

    Pesquisa(resultados, &registro, Arvore, chave);

    resultados->tempoPesquisa[1] = clock();

    if (registro.Chave != 0)
    {
        printf("\nChave encontrada com sucesso!\nChave: %d\nDado 1: %ld\nDado 2: %s\n", registro.Chave, registro.Dado1, registro.Dado2);
    }
    else
    {
        printf("\nChave não encontrada!\n");
    }
}

void arvoreBest(Resultados *resultados, FILE *arquivo, TipoAp Arvore, int quantidade, int situacao, int chave)
{
    TipoReg registro;

    registro.chave = chave;

    // Realiza a pesquisa e verifica o resultado
    resultados->tempoPesquisa[0] = clock();

    int resultado = PesquisaBest(resultados, &registro, &Arvore);

    resultados->tempoPesquisa[1] = clock();

    if (resultado)
    {
        printf("\nChave encontrada com sucesso!\nChave: %d\nDado 1: %ld\nDado 2: %s\n",
               registro.chave, registro.dado1, registro.dado2);
    }
    else
    {
        printf("\nChave não encontrada!\n");
    }
}

void gerador(int quantidade, int situacao)
{
    int i, *chaves = NULL;
    FILE *arquivo;
    TipoRegistro item;

    arquivo = fopen("teste.bin", "wb");

    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo para escrita");
        exit(1);
    }

    srand(time(NULL));

    if (situacao == 3)
    {
        // Aloca memória para o array de chaves
        chaves = malloc(quantidade * sizeof(int));

        if (chaves == NULL)
        {
            printf("Erro ao alocar memória\n");
            fclose(arquivo);
            exit(1);
        }

        // Inicializa o array com valores únicos
        for (i = 0; i < quantidade; i++)
        {
            chaves[i] = i + 1;
        }

        // Embaralha o array de chaves
        for (i = quantidade - 1; i > 0; i--)
        {
            int j = rand() % (i + 1);
            int temp = chaves[i];
            chaves[i] = chaves[j];
            chaves[j] = temp;
        }
    }

    for (i = 0; i < quantidade; i++)
    {
        // Inicializa toda a estrutura com zeros
        memset(&item, 0, sizeof(TipoRegistro));

        // Gera a chave de acordo com a forma que o arquivo deverá ser ordenado
        if (situacao == 1)
        {
            item.Chave = i + 1;
        }
        else if (situacao == 2)
        {
            item.Chave = quantidade - i;
        }
        else if (situacao == 3)
        {
            item.Chave = chaves[i]; // Atribui a chave única embaralhada
        }

        // gera um dado aleatorio
        item.Dado1 = rand() % NUM;

        // gera uma string aleatoria
        for (int j = 0; j < 10; j++)
        {
            item.Dado2[j] = 'A' + (rand() % 26);
        }
        item.Dado2[10] = '\0';

        fwrite(&item, sizeof(TipoRegistro), 1, arquivo);
    }

    if (chaves != NULL)
        free(chaves);

    fclose(arquivo);
}