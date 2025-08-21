//Falcon-180B DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    int n;
    double x, y;
    char op;
    clock_t start, end;
    double cpu_time_used;
    FILE *fp;
    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error: File not found!\n");
        exit(1);
    }
    printf("Enter the number of data points: ");
    scanf("%d", &n);
    double data[n];
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%lf", &data[i]);
    }
    fclose(fp);
    printf("Enter the value of x: ");
    scanf("%lf", &x);
    printf("Enter the operation (+, -, *, /): ");
    scanf(" %c", &op);
    start = clock();
    switch (op) {
        case '+':
            y = 0;
            for (int i = 0; i < n; i++) {
                y += pow(data[i], x);
            }
            printf("The sum is: %.2lf\n", y);
            break;
        case '-':
            y = 0;
            for (int i = 0; i < n; i++) {
                y -= pow(data[i], x);
            }
            printf("The difference is: %.2lf\n", y);
            break;
        case '*':
            y = 1;
            for (int i = 0; i < n; i++) {
                y *= pow(data[i], x);
            }
            printf("The product is: %.2lf\n", y);
            break;
        case '/':
            y = 1;
            for (int i = 0; i < n; i++) {
                y /= pow(data[i], x);
            }
            printf("The quotient is: %.2lf\n", y);
            break;
        default:
            printf("Invalid operation!\n");
    }
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("CPU time used: %.2lf seconds\n", cpu_time_used);
    return 0;
}