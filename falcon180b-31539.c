//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j, k, l;
    char from, to;
    int count = 0;
    int *tower = (int*) malloc(10000*sizeof(int));
    int *stack = (int*) malloc(10000*sizeof(int));
    int *aux = (int*) malloc(10000*sizeof(int));

    srand(time(NULL));
    n = rand()%10 + 1;

    for(i=n; i>=1; i--) {
        tower[i] = i;
    }

    for(i=n; i>=1; i--) {
        printf("Move disk %d from ", i);
        for(j=n; j>=i; j--) {
            printf("*");
        }
        printf(" to ");
        for(k=1; k<i; k++) {
            printf("*");
        }
        printf("\n");
        count++;
        if(count%2 == 0) {
            from = 'A';
            to = 'C';
        }
        else {
            from = 'C';
            to = 'B';
        }
        move(n, i, from, to, tower, aux);
    }
    printf("Total moves: %d\n", count);
    return 0;
}

void move(int n, int i, char from, char to, int *tower, int *aux) {
    if(i == 1) {
        printf("Move disk %d from %c to %c\n", i, from, to);
        tower[to-'A'] = i;
        return;
    }
    int j = i-1;
    while(j >= 1 && tower[j] > tower[i]) {
        j--;
    }
    move(n, j, from, to, tower, aux);
    printf("Move disk %d from %c to %c\n", i, from, to);
    tower[to-'A'] = i;
    move(n, i, to, from, aux, tower);
}