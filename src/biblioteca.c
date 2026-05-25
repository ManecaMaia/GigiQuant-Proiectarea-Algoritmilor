
#include "biblioteca.h"

void Rt(Node *prim) //randament pentru un anumit timp
{

    Node *p, *q;
    p = prim;
    prim->randament = 0;
    for (q = prim->next; q->next != NULL; q = q->next, p = p->next)
    {
        q->next->randament = (q->next->valoare - p->next->valoare) / p->next->valoare; //randamentul zilei a=
    }
}
double miu(const Node *prim, int N) //randamentul mediu al portofoliului
{
    double suma = 0.0;
    for (Node *p = prim->next->next; p != NULL; p = p->next)
    {
        suma += p->randament;
    }
    return suma / (N - 1); //N-1 randamente pt N preturi(primul n are)
}
double vol(const Node *prim, double miu, int N) //volatilitatea
{
    double suma = 0;
    for (Node *p = prim->next->next; p != NULL; p = p->next)
    {
        suma = (p->randament - miu) * (p->randament - miu) + suma;
    }
    return sqrt(suma / (N - 1));
}
double S(double miu, double vol) //Sharpe Ratio
{
    return miu / vol; 
}

void addAtBeginning(Node **prim, double P)
{

    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->valoare = P;
    newNode->next = *prim;
    *prim = newNode;
}

void addAtEnd(Node **prim, double P)
{
    Node *aux = *prim;
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->valoare = P;
    newNode->next = NULL;
    newNode->randament = 0;
    if (*prim == NULL)
        addAtBeginning(prim, P);
    else
    {
        while (aux->next != NULL)
            aux = aux->next;

        aux->next = newNode;
        newNode->next = NULL;
    }
}

Node *new_node()
{
    Node *new = (Node *)malloc(sizeof(Node));
    if (!new)
        return NULL;

    new->next = NULL;
    new->randament = 0;
    new->valoare = 0;

    return new;
}

void task1(FILE *fi, FILE *fo)
{
    Node *prim = new_node();
    int N; //nr zile
    double P; //valoarea actiunii
    fscanf(fi, "%d", &N);

    for (int i = 0; i < N; i++)
    {

        fscanf(fi, "%lf", &P);
        addAtEnd(&prim, P);
    }

    Rt(prim);
    double Miu = miu(prim, N);
    double Vol = vol(prim, Miu, N);
    double s = S(Miu, Vol);

    Vol = trunc(Vol * 1000.0) / 1000.0;  
    Miu = trunc(Miu * 1000.0) / 1000.0;
    s = trunc(s * 1000.0) / 1000.0;
    fprintf(fo, "%.3lf\n%.3lf\n%.3lf\n", Miu, Vol, s);
    while (prim != NULL)
    {
        Node *temp = prim;
        prim = prim->next;
        free(temp);
    }
}