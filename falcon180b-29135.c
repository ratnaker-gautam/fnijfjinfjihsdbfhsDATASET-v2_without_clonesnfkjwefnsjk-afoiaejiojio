//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 1000000

int isPrime(int num);
void generatePrimes(int max, FILE *fp);

int main(int argc, char *argv[]) {
    int max = MAX_NUM;
    char filename[20];
    printf("Enter the maximum number: ");
    scanf("%d", &max);
    printf("Enter the output file name: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file.");
        exit(0);
    }

    generatePrimes(max, fp);

    fclose(fp);
    return 0;
}

int isPrime(int num) {
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

void generatePrimes(int max, FILE *fp) {
    int num, count = 0, primes[MAX_NUM];
    memset(primes, 1, sizeof(primes));

    for (num = 2; num <= max; num++) {
        if (primes[num] == 1) {
            fprintf(fp, "%d\n", num);
            count++;
        }
        if (count == MAX_NUM) {
            break;
        }
    }
}