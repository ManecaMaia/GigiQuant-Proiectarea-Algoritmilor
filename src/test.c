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
    
   

  fclose(fo);
    return 0;
   
}

