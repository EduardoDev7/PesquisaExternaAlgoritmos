#ifndef ARVOREBEST_H
#define ARVOREBEST_H

#include <stdio.h>

#include "funcoes.h"

// #define taman 5000
#define M 2
#define MM (2 * M)
typedef int TipoChave;

// typedef struct TipoReg
// {
//     int chave;
//     long int dado1;
//     char dado2[taman];
// } TipoReg;

typedef enum
{
    Interna,
    Externa
} TipoIntExt; // tipo enumerado

typedef struct TipoPag *TipoAp;

typedef struct TipoPag
{
    TipoIntExt pt; // pt diz se vai ser pagina interna ou externa

    union
    {
        struct
        {
            int ni;
            TipoChave ri[2 * M];
            TipoAp pi[2 * M + 1];
        } interna; // estrutura de uma pagina interna

        struct
        {
            int ne;
            TipoReg re[2 * M];
        } externa; // estrutura de uma pagina externa
    } uniao;

} TipoPag;

void Inicializa(TipoAp *Arvore);
int PesquisaBest(Resultados *resultados, TipoReg *x, TipoAp *ap);
void CriaArvoreBest(Resultados *resultados, FILE *arquivo, int quantidade, TipoAp *Arvore);
void InsereArv(Resultados *resultados, TipoReg registro, TipoAp Ap, short *Cresceu, TipoReg *Retorno, TipoAp *ApRetorno);
void InsereReg(Resultados *resultados, TipoReg registro, TipoAp *Ap);
void InserePaginaExterna(Resultados *resultados, TipoAp Ap, TipoReg Chave);
void LiberaArvoreBest(TipoAp *arvore);
void ImprimirChavesExternas(TipoAp pagina);
#endif