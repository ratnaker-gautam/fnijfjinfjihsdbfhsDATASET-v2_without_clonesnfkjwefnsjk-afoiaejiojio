//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 //Number of sites
#define T 100 //Number of iterations

int site[N][3]; //Site variables
int top[N]; //Top variables

void init() {
    int i, j;
    for(i = 0; i < N; i++) {
        site[i][0] = 0;
        site[i][1] = 0;
        site[i][2] = 0;
    }
    for(i = 0; i < N; i++) {
        top[i] = 0;
    }
}

void create() {
    int i, j;
    for(i = 0; i < N; i++) {
        for(j = 0; j < 3; j++) {
            site[i][j] = rand() % 2;
        }
    }
}

void display() {
    int i, j;
    for(i = 0; i < N; i++) {
        for(j = 0; j < 3; j++) {
            if(site[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    for(i = 0; i < N; i++) {
        for(j = 0; j < 3; j++) {
            if(site[i][j] == 1) {
                for(k = 0; k < 3; k++) {
                    if(k!= j) {
                        site[i][k] = 1;
                        top[i] |= (1 << k);
                    }
                }
            }
        }
    }
}

void update() {
    int i, j, k;
    for(i = 0; i < N; i++) {
        for(j = 0; j < 3; j++) {
            if((site[i][j] == 1) && (top[i] & (1 << j))) {
                for(k = 0; k < 3; k++) {
                    if(k!= j) {
                        if((site[i][k] == 0) && ((top[i] & (1 << k)) == 0)) {
                            site[i][k] = 1;
                            top[i] |= (1 << k);
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int i, j, k;
    srand(time(NULL));
    init();
    create();
    for(i = 0; i < T; i++) {
        display();
        percolate();
        update();
    }
    return 0;
}