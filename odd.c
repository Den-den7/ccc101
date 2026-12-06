#include "stdio.h"

void main(){
   int den;
   int gamao;
   printf("input a number: ");
   scanf("%d", &den);
   gamao = den;
   while(den>=1){
    den = den - 2;
   }
   if(den==0){
    printf("the number %d is even", gamao);
   }else{
    printf("the number %d is odd", gamao);
   }
}
