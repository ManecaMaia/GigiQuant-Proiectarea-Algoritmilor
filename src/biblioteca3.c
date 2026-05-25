#include "biblioteca.h"

void adaugareStock(TreeNode *node, char *symbol)
{
    StockList *new_stock = (StockList *)malloc(sizeof(StockList));
    strncpy(new_stock->symbol, symbol, MAX_SYM);
    new_stock->symbol[MAX_SYM - 1] = '\0';
    new_stock->next = NULL;

    if (node->stocks == NULL)
    {
        node->stocks = new_stock;
    }
    else
    {
        StockList *temp = node->stocks;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = new_stock;
    }
}

TreeNode *creare_nod_nou()
{
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    node->stocks = NULL;
    node->left = node->right = NULL;
    node->adancime = 0;
    return node;
}

void inserare(TreeNode *radacina, char *symbol, double *pret, int zile)
{
    TreeNode *nodcurent = radacina;
    adaugareStock(nodcurent, symbol);

    for (int zi = 1; zi < zile; zi++)
    {
        if (pret[zi] < pret[zi - 1])
        {
            if (nodcurent->left == NULL)
                nodcurent->left = creare_nod_nou();
            nodcurent = nodcurent->left;
        }
        else
        {
            if (nodcurent->right == NULL)
                nodcurent->right = creare_nod_nou();
            nodcurent = nodcurent->right;
        }

        adaugareStock(nodcurent, symbol);
    }
}

int cale(TreeNode *node, char *symbol, int *cale_nod, int adancime)
{
    if (!node)
        return 0;

    int exista_frunze = (node->left == NULL && node->right == NULL);
    if (exista_frunze)
    {
        for (StockList *new_stock = node->stocks; new_stock; new_stock = new_stock->next)
            if (strcmp(new_stock->symbol, symbol) == 0)
                return 1;
        return 0;
    }
    cale_nod[adancime] = 0;
    if (node->left)
    {
        if (cale(node->left, symbol, cale_nod, adancime + 1))
            return 1;
    }
    cale_nod[adancime] = 1;
    if (node->right)
    {
        if (cale(node->right, symbol, cale_nod, adancime + 1))
            return 1;
    }

    return 0;
}
TreeNode *oglindire(TreeNode *node, int *cale_nod, int zile_totale, int adancime)
{
    if (node == NULL)
        return NULL;
    if (adancime == zile_totale)
        return node;
    if (cale_nod[adancime] == 0) //actiunea merge la stg
        return oglindire(node->right, cale_nod, zile_totale, adancime + 1);
    return oglindire(node->left, cale_nod, zile_totale, adancime + 1);
}

void eliberare_memorie(TreeNode *node)
{
    if (node == NULL)
        return;
    eliberare_memorie(node->left);
    eliberare_memorie(node->right);
    StockList *stock = node->stocks;
    while (stock != NULL)
    {
        StockList *tm = stock;
        stock = stock->next;
        free(tm);
    }
    free(node);
}

void Task3(FILE *fi, FILE *fo)
{
    char symbol[MAX_STOCKS][MAX_SYM];

    double pret_stocks[MAX_STOCKS][1000];    //pretul act i in ziua zi
    char perechi_oglindite[1024];
    int contor_stocks = 0, contor_zile = 0;

    if (fgets(perechi_oglindite, sizeof(perechi_oglindite), fi))
    {
        const char *tok = strtok(perechi_oglindite, ",\n");
        while (tok != NULL && contor_stocks < MAX_STOCKS)
        {
            strncpy(symbol[contor_stocks++], tok, MAX_SYM - 1);
            tok = strtok(NULL, ",\n\r");
        }
    }

    while (fgets(perechi_oglindite, sizeof(perechi_oglindite), fi) && contor_zile < 1000)
    {
        const char *pret_curent = strtok(perechi_oglindite, ",\n");
        int index = 0;
        while (pret_curent != NULL && index < contor_stocks)
        {
            sscanf(pret_curent, "%lf", &pret_stocks[index][contor_zile]);
            index++;
            pret_curent = strtok(NULL, ",\n");
        }
        contor_zile++;
    }

    fclose(fi);

    TreeNode *radacina = creare_nod_nou();
    for (int i = 0; i < contor_stocks; i++)
    {
        inserare(radacina, symbol[i], pret_stocks[i], contor_zile);  //creare arbore
    }
    int perechi_gasite = 1;
    for (int i = 0; i < contor_stocks; i++)
    {
        int drum[1000];  

        if (cale(radacina, symbol[i], drum, 0))   //traseu din prima pana in ult zi
        {
            TreeNode *nod_oglindit = oglindire(radacina, drum, contor_zile - 1, 0);
            if (nod_oglindit != NULL && nod_oglindit->stocks != 0)
            {
                StockList *actiune_curenta = nod_oglindit->stocks;
                while (actiune_curenta)
                {

                    int j = 0;
                    while (j < contor_stocks && strcmp(symbol[j], actiune_curenta->symbol) != 0)
                        j++;
                    if (j < contor_stocks && i < j)      //previne o afis dubla
                    {
                        if (perechi_gasite == 1)
                            perechi_gasite = 0;
                        else
                            fprintf(fo, "\n");
                        fprintf(fo, "%s-%s", symbol[i], actiune_curenta->symbol);
                    }

                    actiune_curenta = actiune_curenta->next;
                }
            }
        }
    }
    eliberare_memorie(radacina);
}