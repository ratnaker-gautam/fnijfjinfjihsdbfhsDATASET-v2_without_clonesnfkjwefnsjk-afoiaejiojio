//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 100
#define PRIME 17

int arr[MAX];

void generate_keys() {
    int i, j;
    for(i=0; i<MAX; i++) {
        arr[i] = rand() % (PRIME-1) + 2;
    }

    printf("Public key:\n");
    for(i=0; i<MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int gcd(int a, int b) {
    if(b == 0) {
        return a;
    }
    return gcd(b, a%b);
}

int power(int base, int exponent) {
    int result = 1;
    for(int i=0; i<exponent; i++) {
        result *= base;
    }
    return result;
}

void encrypt(int plaintext, int *ciphertext) {
    int n = 0, e = 0;
    while(1) {
        if(gcd(arr[n], plaintext) == 1) {
            e = n;
            break;
        }
        n++;
    }

    *ciphertext = power(arr[e], plaintext);
}

void decrypt(int ciphertext, int *plaintext) {
    int d = arr[0];
    int n = 0;
    while(gcd(d, arr[n])!= 1) {
        n++;
    }

    *plaintext = power(ciphertext, d);
}

int main() {
    int plaintext, ciphertext;
    generate_keys();

    printf("Enter a message to encrypt: ");
    scanf("%d", &plaintext);

    encrypt(plaintext, &ciphertext);
    printf("Encrypted message: %d\n", ciphertext);

    decrypt(ciphertext, &plaintext);
    printf("Decrypted message: %d\n", plaintext);

    return 0;
}