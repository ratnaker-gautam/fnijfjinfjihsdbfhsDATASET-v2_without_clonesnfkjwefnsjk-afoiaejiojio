//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1000
#define G 9.81

double x[SIZE];
double v[SIZE];
double a[SIZE];

void init() {
    int i;
    for(i = 0; i < SIZE; i++) {
        x[i] = 0;
        v[i] = 0;
        a[i] = 0;
    }
}

void update(int n) {
    int i;
    for(i = 0; i < n; i++) {
        x[i] += v[i];
        v[i] += a[i];
        a[i] += G;
    }
}

void print() {
    int i;
    for(i = 0; i < SIZE; i++) {
        printf("%lf ", x[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init();
    int n = rand() % SIZE;
    x[n] = 10;
    v[n] = 10;
    a[n] = 0;
    double dt = 0.1;
    int i = 0;
    while(1) {
        update(n);
        print();
        if(i++ % 100 == 0) {
            dt += 0.001;
        }
    }
    return 0;
}