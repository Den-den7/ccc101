#include "stdio.h"

int maximum(int den[]){
    int max = den[0];

    for (int i=0; i < 10; i++){
        if (den[i] > max)
           max = den[i];
    }
    return max;
}

int minimum(int gamao[]){
    int min = gamao[0];

    for (int i=0; i < 10; i++){
        if (gamao[i] < min)
           min = gamao[i];
    }
    return min;
}

void main(){
    int den[10], gamao[10];
    int i;

    printf("enter 10 numbers: \n");

    for (i=0; i < 10; i++){
        scanf("%i", &den[i]);
        gamao[i] = den[i];

    }

    printf("\nMaximum number is: %i", maximum(den));
    printf("\nMinimum number is: %i", minimum(gamao));

}

