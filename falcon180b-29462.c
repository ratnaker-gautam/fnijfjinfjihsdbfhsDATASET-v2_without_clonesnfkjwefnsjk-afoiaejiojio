//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000

// Function to check if a number is prime
int is_prime(int num) {
    int i;
    for(i=2;i<=num/2;i++) {
        if(num%i==0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int i,j,count=0;
    int num[MAX_NUM],flag[MAX_NUM];
    int *ptr;

    // Initialize all numbers as prime
    for(i=0;i<MAX_NUM;i++) {
        num[i] = i+1;
        flag[i] = 1;
    }

    // Sieve of Eratosthenes algorithm
    for(i=2;i<=sqrt(MAX_NUM);i++) {
        if(flag[i]==1) {
            for(j=i*i;j<=MAX_NUM;j+=i) {
                flag[j] = 0;
            }
        }
    }

    // Generate prime numbers up to MAX_NUM
    ptr = num;
    for(i=2;i<=MAX_NUM;i++) {
        if(flag[i]==1) {
            *ptr++ = i;
            count++;
        }
    }

    // Print the prime numbers
    printf("Total prime numbers generated: %d\n",count);
    printf("Prime numbers:\n");
    for(i=0;i<count;i++) {
        printf("%d ",*(num+i));
    }

    return 0;
}