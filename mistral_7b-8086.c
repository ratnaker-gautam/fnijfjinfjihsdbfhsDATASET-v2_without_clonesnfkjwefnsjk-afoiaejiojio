//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: random
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX 100000
#define SZ 10
typedef struct {
    int arr[MAX];
    int size;
} prime_t;
prime_t p;
void sieve_of_Eratosthenes(prime_t *p) {
    int i, j, sqrt_max = sqrt(MAX);
    memset(p->arr, 0, sizeof(p->arr));
    p->size = 0;
    p->arr[0] = 2;
    p->arr[1] = 2;
    p->size++;
    for (i = 0; i < sqrt_max; i++) {
        if (p->arr[i] == 0) {
            for (j = i * i; j < MAX; j += i) {
                p->arr[j] = i;
            }
        }
    }
    for (i = sqrt_max + 1; i < MAX; i++) {
        if (p->arr[i] == 0) {
            p->arr[p->size] = i;
            p->size++;
        }
    }
}
bool is_prime(int num) {
    int i;
    if (num <= 1) {
        return false;
    }
    for (i = 0; i < p.size; i++) {
        if (p.arr[i] > num / 2) {
            break;
        }
        if (num % p.arr[i] == 0) {
            return false;
        }
    }
    return true;
}
void print_primes(int start, int end) {
    int i;
    for (i = start; i <= end; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
}
int main(int argc, char const *argv[]) {
    int start, end;
    char *str;
    p.size = 0;
    sieve_of_Eratosthenes(&p);
    srand(time(NULL));
    if (argc < 3) {
        printf("Usage : %s <start> <end>\n", argv[0]);
        return 1;
    }
    start = atoi(argv[1]);
    end = atoi(argv[2]);
    str = malloc(SZ * sizeof(char));
    sprintf(str, "Primes between %d and %d :\n", start, end);
    printf("%s", str);
    print_primes(start, end);
    free(str);
    return 0;
}