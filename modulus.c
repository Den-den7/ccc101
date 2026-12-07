#include "stdio.h"

void main() {
    int den;
    int gamao;
    printf("input a number: ");
    scanf("%d", &den);
    gamao = den;
    
    if(den%2==0){
    printf("the number %d is even", gamao);
    }else{
    printf("the number %d is odd", gamao);
    }
}