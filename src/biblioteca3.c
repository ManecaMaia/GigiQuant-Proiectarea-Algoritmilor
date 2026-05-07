#include "biblioteca.h"

      void adaugareStock(TreeNode *node,char *symbol){
         StockList *new_stock=(StockList*)malloc(sizeof(StockList));
         strncpy(new_stock->symbol,symbol,MAX_SYM);
         new_stock->symbol[MAX_SYM - 1]='\0';
         new_stock->next = NULL;
         
         if(node->stocks == NULL){
          node->stocks = new_stock;
         }
         else {
          StockList *temp = node->stocks;
          while(temp->next != NULL)
          temp = temp->next;
          temp->next = new_stock;
         }
      }

      TreeNode* creare_nod_nou(){
        TreeNode * node=(TreeNode*)malloc(sizeof(TreeNode));
        node->stocks = NULL;
        node->left = node->right = NULL;
        node->adancime = 0;
        return node;
      }

      void inserare(TreeNode *radacina,char *symbol,double *pret,int zile){
        TreeNode *nodcurent = radacina;
        adaugareStock(nodcurent,symbol);

        for(int zi=1;zi<zile;zi++){
            if(pret[zi] < pret[zi - 1]){
                if(nodcurent->left == NULL)
                nodcurent->left = creare_nod_nou();
                nodcurent = nodcurent->left;
            }
            else{
                if(nodcurent->right == NULL)
                nodcurent->right = creare_nod_nou();
                nodcurent = nodcurent->right;
            }

            adaugareStock(nodcurent,symbol);
        }
      }

      int cale(TreeNode *node,char *symbol,int *cale_nod,int adancime){
        if(!node) return 0;

        int exista_frunze = (node->left == NULL && node->right == NULL);
        if(exista_frunze){
            for(StockList *new_stock = node->stocks;new_stock; new_stock = new_stock->next)
            if(strcmp(new_stock->symbol,symbol) == 0)
            return 1;
            return 0;
        }
        if(node->left){
        cale_nod[adancime] = 0;
        if(cale(node->left,symbol,cale_nod,adancime +1)) 
        return 1;
        }
        if(node->right){
        cale_nod[adancime] = 1;
        if(cale(node->right,symbol,cale_nod,adancime +1))
        return 1;
        }

        return 0;
      }
        TreeNode* oglindire(TreeNode* node,int *cale_nod,int zile_totale,int adancime){
          if(node == NULL) return NULL;
          if(adancime == zile_totale  ) return node;
          if(cale_nod[adancime] == 0)
          return oglindire(node->right, cale_nod,zile_totale,adancime+1);
          return oglindire(node->left, cale_nod,zile_totale,adancime+1);
     }
