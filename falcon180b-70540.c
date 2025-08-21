//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRIME 100
#define MAX_SIZE 100

//Function to generate a prime number
int generatePrime() {
    int prime = 2;
    while(prime <= MAX_PRIME) {
        if(isPrime(prime)) {
            return prime;
        }
        prime++;
    }
    return -1;
}

//Function to check if a number is prime
int isPrime(int num) {
    if(num <= 1) {
        return 0;
    }
    for(int i=2; i<=num/2; i++) {
        if(num%i == 0) {
            return 0;
        }
    }
    return 1;
}

//Function to generate public and private keys
void generateKeys(int prime, int *publicKey, int *privateKey) {
    int g = 3;
    while(gcd(g, prime)!= 1) {
        g++;
    }
    *publicKey = g;
    *privateKey = generatePrime();
}

//Function to encrypt a message
int encrypt(int message, int publicKey, int prime) {
    int encrypted = 1;
    int temp = message;
    while(temp!= 0) {
        encrypted = (encrypted * publicKey) % prime;
        temp /= 10;
    }
    return encrypted;
}

//Function to decrypt a message
int decrypt(int encrypted, int privateKey, int prime) {
    int decrypted = 0;
    int temp = encrypted;
    while(temp!= 0) {
        decrypted = (decrypted * privateKey) % prime;
        temp /= 10;
    }
    return decrypted;
}

//Function to find GCD of two numbers
int gcd(int a, int b) {
    while(b!= 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

//Main function
int main() {
    int prime, publicKey, privateKey;
    prime = generatePrime();
    generateKeys(prime, &publicKey, &privateKey);
    int message = 12345;
    int encrypted = encrypt(message, publicKey, prime);
    int decrypted = decrypt(encrypted, privateKey, prime);
    printf("Original message: %d\n", message);
    printf("Encrypted message: %d\n", encrypted);
    printf("Decrypted message: %d\n", decrypted);
    return 0;
}