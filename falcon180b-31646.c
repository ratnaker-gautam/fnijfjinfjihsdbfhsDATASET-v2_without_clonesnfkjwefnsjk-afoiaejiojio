//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: curious
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000000
#define TRUE 1
#define FALSE 0

int isPrime(int n) {
    int i;
    for(i=2; i<=sqrt(n); i++) {
        if(n%i==0) {
            return FALSE;
        }
    }
    return TRUE;
}

int main() {
    int i, j, k, count=0, n, prime[MAX];
    time_t t;
    srand(time(&t));
    for(i=0; i<MAX; i++) {
        prime[i] = TRUE;
    }
    for(i=2; i<=MAX; i++) {
        if(prime[i]) {
            for(j=i*i; j<=MAX; j+=i) {
                prime[j] = FALSE;
            }
        }
    }
    printf("Enter the number of prime numbers you want to generate: ");
    scanf("%d", &n);
    for(i=0; i<n; i++) {
        do {
            k = rand()%MAX;
        } while(prime[k]==FALSE);
        printf("%d\n", k);
        prime[k] = FALSE;
        count++;
    }
    if(count==n) {
        printf("Successfully generated %d prime numbers!\n", n);
    } else {
        printf("Sorry, could not generate %d prime numbers.\n", n);
    }
    return 0;
}