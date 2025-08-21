//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_ITER 1000
#define EPSILON 0.0001

int main() {
    int i, j, n, iter;
    double x, y, eps, sum, term, pi;
    double *c, *s;
    
    printf("Enter the number of terms: ");
    scanf("%d", &n);
    
    c = (double*) malloc(n * sizeof(double));
    s = (double*) malloc(n * sizeof(double));
    
    for (i = 0; i < n; i++) {
        c[i] = 1.0;
        s[i] = 0.0;
    }
    
    printf("Enter the value of x: ");
    scanf("%lf", &x);
    
    eps = EPSILON;
    sum = 0.0;
    
    for (iter = 0; iter < MAX_ITER; iter++) {
        term = c[0] * pow(x, n);
        for (i = 1; i < n; i++) {
            y = x * (i - 1);
            term += c[i] * pow(y, n);
        }
        sum += term;
        
        if (fabs(term) < eps) {
            break;
        }
        
        for (i = 0; i < n; i++) {
            s[i] = s[i] + c[i] * term;
        }
        
        for (i = 0; i < n; i++) {
            c[i] = c[i + 1];
        }
    }
    
    printf("The value of pi is: %.10lf\n", sum);
    
    free(c);
    free(s);
    
    return 0;
}