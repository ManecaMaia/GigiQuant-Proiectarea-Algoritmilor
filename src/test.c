#include "biblioteca.h"
#include <stdio.h>
#include <math.h>
#include<string.h>

#define MAX_SYM 5
#define MAX_STOCKS 10

int main(int argc,const char *argv[])
{

    
    FILE *fi =fopen(argv[1], "r");
    FILE *fo = fopen(argv[2], "w");


    
 
    if(strstr(argv[1],"data1.in") != NULL || strstr(argv[1],"data2.in") != NULL || strstr(argv[1],"data3.in") != NULL || strstr(argv[1],"data4.in") != NULL || strstr(argv[1],"data5.in") != NULL){
    task1(fi,fo);
    }
   else if(strstr(argv[1],"data6.in") != NULL || strstr(argv[1],"data7.in") != NULL || strstr(argv[1],"data8.in") != NULL || strstr(argv[1],"data9.in") != NULL || strstr(argv[1],"data10.in") != NULL){
   task2(fi,fo);
    }
 else if(strstr(argv[1],"data11.in") != NULL || strstr(argv[1],"data12.in") != NULL || strstr(argv[1],"data13.in") != NULL || strstr(argv[1],"data14.in") != NULL || strstr(argv[1],"data15.in") != NULL){
    
   char symbol[MAX_STOCKS][MAX_SYM];
    double pret_stocks[MAX_STOCKS][1000];
    char perechi_oglindite[1024];
    int contor_stocks =0,contor_zile =0;

    if(fgets(perechi_oglindite,sizeof(perechi_oglindite),fi)) {
        char *tok =strtok(perechi_oglindite,",\n");
        while(tok != NULL&& contor_stocks < MAX_STOCKS){
            strncpy(symbol[contor_stocks++],tok,MAX_SYM -1);
            tok = strtok(NULL,",\n\r");
        }
    }

    while(fgets(perechi_oglindite,sizeof(perechi_oglindite),fi) && contor_zile < 1000){
        char *pret_curent = strtok(perechi_oglindite,",\n");
        int index = 0;
        while(pret_curent!= NULL && index <contor_stocks){
            sscanf(pret_curent,"%lf",&pret_stocks[index][contor_zile]);
            index++;
            pret_curent = strtok(NULL,",\n");
        }
        contor_zile++;
    }

    
    fclose(fi);

    

    TreeNode* radacina = creare_nod_nou();
    for(int i=0;i<contor_stocks;i++)
    {
        inserare(radacina,symbol[i],pret_stocks[i],contor_zile);

    }
     for(int i =0;i<contor_stocks;i++){
        int drum[1000];
        
        
       
        if(cale(radacina,symbol[i],drum,0)){
            TreeNode * nod_oglindit = oglindire(radacina,drum,contor_zile -1,0);
            if(nod_oglindit != NULL && nod_oglindit->stocks !=0){
                StockList *actiune_curenta = nod_oglindit->stocks;
                while(actiune_curenta){
                    
                     int j=0;
                        while(j<contor_stocks && strcmp(symbol[j],actiune_curenta->symbol) != 0)
                        j++;
                        if(j<contor_stocks && i<j)
                        fprintf(fo, "%s-%s\n",symbol[i],actiune_curenta->symbol);
                        actiune_curenta=actiune_curenta->next;
                    }
                    
                }
            }

        }

  fclose(fo);
    return 0;
}
}

