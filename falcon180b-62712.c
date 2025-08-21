//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 1000000
#define MAX_ITER 100
#define EPSILON 0.000001

int isPerfectSquare(int num);
double findSquareRoot(int num, int maxIter);

int main() {
    int num;
    int iter;
    double sqrtNum;
    int isPerfect;
    double startTime, endTime;
    double elapsedTime;
    double result;

    srand(time(NULL));
    num = rand() % MAX_NUM + 1;
    iter = rand() % MAX_ITER + 1;

    startTime = clock();
    sqrtNum = findSquareRoot(num, iter);
    endTime = clock();
    elapsedTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    printf("Square root of %d is %.*f\n", num, iter, sqrtNum);
    printf("Elapsed time: %.4f seconds\n", elapsedTime);

    return 0;
}

int isPerfectSquare(int num) {
    int i;
    for (i = 1; i * i <= num; i++) {
        if (i * i == num) {
            return 1;
        }
    }
    return 0;
}

double findSquareRoot(int num, int maxIter) {
    int iter;
    double sqrtNum;
    double guess;

    guess = num / 2.0;
    iter = 0;
    while (iter < maxIter) {
        sqrtNum = guess;
        guess = (guess + num / guess) / 2.0;
        iter++;
        if (fabs(guess - sqrtNum) < EPSILON) {
            break;
        }
    }

    return sqrtNum;
}