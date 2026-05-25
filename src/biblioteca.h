#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#define MAX_SYM 5
#define MAX_STOCKS 10
#define MAX_STARE 100

typedef struct Node
{
    double valoare;
    double randament;
    struct Node *next;
} Node;

typedef struct Arbitraj
{
    int zi;
    double dif;
    char piete[100];
} Arbitraj;

typedef struct Stiva //la task 2-pt preturi
{
    double pret;
    struct Stiva *next;
} Stiva;

typedef struct CoadaNode //la task 2-pt oport. de arb.
{
    Arbitraj val;
    struct CoadaNode *next;
} CoadaNode;

typedef struct
{
    CoadaNode *front, *rear;
} Coada;

// task3
typedef struct StockList
{
    char symbol[MAX_SYM];
    struct StockList *next;
} StockList;

typedef struct TreeNode
{
    StockList *stocks;
    struct TreeNode *left;
    struct TreeNode *right;
    int adancime;
} TreeNode;

// task 4

typedef struct
{
    long long numarator;
    long long numitor;
} Fractie;

void push(Stiva **top, double v);
double pop(Stiva **top);
Coada *createCoada();
void enCoada(Coada *c, Arbitraj v);
void stergeCoada(Coada *c);

Node *new_node();
void Rt(Node *prim);
double miu(const Node *prim, int N);
double vol(const Node *prim, double miu, int N);
double S(double miu, double vol);
void addAtEnd(Node **prim, double P);

void task1(FILE *fi, FILE *fo);
void task2(FILE *fi, FILE *fo);
void Task3(FILE *fi, FILE *fo);
void Task4(FILE *fi, FILE *fo);

void adaugareStock(TreeNode *node, char *symbol);
TreeNode *creare_nod_nou();
void inserare(TreeNode *radacina, char *symbol, double *pret, int zile);
int cale(TreeNode *node, char *symbol, int *cale_nod, int adancime);
TreeNode *oglindire(TreeNode *node, int *cale_nod, int zile_totale, int adancime);
void eliberare_memorie(TreeNode *node);

long cmmdc(long a, long b);
Fractie finala_simplificata(long long numarator, long long numitor);
Fractie fractii_adunare(Fractie f1, Fractie f2);
Fractie inmultire_tranzitie(Fractie probabilitate_zi_curenta, int num, int numi);
void afisare(Fractie frac, FILE *fo);


//double* get_open_prices(const char* symbol, const char* interval, const char* range, int *count_out);