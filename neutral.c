#include "stdio.h"

void main() {
    int den;
    float gamao;

    printf("Enter two numbers: (int float) ");
    scanf("%i %f" , &den, &gamao);

    if (den == 0)  printf("%i is neutral.\n", den);
    else if (den < 0) printf("%i is negative.\n", den);
    else printf("%i is positive.\n", den);

        if (gamao == 0)   printf("%f is neutral.\n", gamao);
    else if (gamao < 0) printf("%f is negative.\n", gamao);
    else printf("%f is positive.\n", gamao);
}