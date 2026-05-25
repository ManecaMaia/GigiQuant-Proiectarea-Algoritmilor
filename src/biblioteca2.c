#include "biblioteca.h"

// operatii stiva

void push(Stiva **top, double v)   //dupa push-uri:varf stiva=cel mai recent pret
{
    Stiva *newNode = (Stiva *)malloc(sizeof(Stiva));
    newNode->pret = v;
    newNode->next = *top;
    *top = newNode;
}

double pop(Stiva **top)
{
    if (*top == NULL)
        return -1.0;
    Stiva *temp = *top;
    double aux = temp->pret;
    *top = (*top)->next;
    free(temp);
    return aux;
}

// opreratii coada

Coada *createCoada()
{
    Coada *c = (Coada *)malloc(sizeof(Coada));
    if (c == NULL)
        return NULL;
    c->front = NULL;
    c->rear = NULL;
    return c;
}

void enCoada(Coada *c, Arbitraj v)
{
    CoadaNode *newNode = (CoadaNode *)malloc(sizeof(CoadaNode));
    newNode->val = v;
    newNode->next = NULL;
    if (c->rear == NULL)
    {
        c->front = c->rear = newNode;
    }
    else
    {
        c->rear->next = newNode;
        c->rear = newNode;
    }
}

void stergeCoada(Coada *c)
{
    if (c == NULL)
        return;

    CoadaNode *curr = c->front;
    while (curr != NULL)
    {
        CoadaNode *temp = curr;
        curr = curr->next;
        free(temp);
    }
    free(c);
}

void task2(FILE *fi, FILE *fo)
{
    char piata1[100], piata2[100], piata3[100];
    Stiva *stiva1 = NULL, *stiva2 = NULL, *stiva3 = NULL;
    double valoare;

    if (fscanf(fi, "%[^\n]", piata1) == 1) 
    {
        while (fscanf(fi, "%lf", &valoare) == 1)
        {
            push(&stiva1, valoare);
        }
    }

    if (fscanf(fi, "%[^\n]", piata2) == 1)
    {
        while (fscanf(fi, "%lf", &valoare) == 1)
        {
            push(&stiva2, valoare);
        }
    }
    if (fscanf(fi, "%[^\n]", piata3) == 1)
    {
        while (fscanf(fi, "%lf", &valoare) == 1)
        {
            push(&stiva3, valoare);
        }
    }

   
    Coada *c = createCoada();

    int zi = 1;
    while (stiva1 != NULL && stiva2 != NULL && stiva3 != NULL)
    {
        double valoare1 = pop(&stiva1), valoare2 = pop(&stiva2), valoare3 = pop(&stiva3); //extragem preturi din aceeasi zi
        if (valoare1 == valoare2 && valoare1 != valoare3)
        {
            Arbitraj oportun = {zi, fabs(valoare3 - valoare1)};
            strcpy(oportun.piete, piata3);
            enCoada(c, oportun);
        }
        else if (valoare1 == valoare3 && valoare1 != valoare2)
        {
            Arbitraj oportun = {zi, fabs(valoare2 - valoare1)};
            strcpy(oportun.piete, piata2);
            enCoada(c, oportun);
        }
        else if (valoare2 == valoare3 && valoare2 != valoare1)
        {
            Arbitraj oportun = {zi, fabs(valoare1 - valoare2)};
            strcpy(oportun.piete, piata1);
            enCoada(c, oportun);
        }
        zi++;
    }

    CoadaNode *curr = c->front;
    while (curr)
    {

        fprintf(fo, "ziua %d - %.2f - %s\n", curr->val.zi, curr->val.dif, curr->val.piete);
        curr = curr->next;
    }

    while (stiva1 != NULL)
        pop(&stiva1);
    while (stiva2 != NULL)
        pop(&stiva2);
    while (stiva3 != NULL)
        pop(&stiva3);
    stergeCoada(c);
}