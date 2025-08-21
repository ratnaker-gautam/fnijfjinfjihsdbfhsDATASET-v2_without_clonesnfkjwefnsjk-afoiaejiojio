//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 1000000
#define PRIME_NUM 31
#define PUBLIC_KEY 3
#define PRIVATE_KEY (MAX_NUM - 1)

// Function to generate prime numbers
int is_prime(int num) {
    int i;
    if (num <= 1) {
        return 0;
    }
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate public and private keys
void generate_keys() {
    int i, j;
    int num1 = rand() % MAX_NUM + 1;
    int num2 = rand() % MAX_NUM + 1;

    while (!is_prime(num1) ||!is_prime(num2)) {
        num1 = rand() % MAX_NUM + 1;
        num2 = rand() % MAX_NUM + 1;
    }

    printf("Public key: %d\n", num1);
    printf("Private key: %d\n", num2);
}

// Function to encrypt message
int encrypt(int message, int public_key) {
    return (int)pow(message, public_key) % MAX_NUM;
}

// Function to decrypt message
int decrypt(int encrypted_message, int private_key) {
    return (int)pow(encrypted_message, private_key) % MAX_NUM;
}

// Main function
int main() {
    srand(time(NULL));
    generate_keys();

    int choice, message, encrypted_message;

    do {
        printf("\n\nPublic key: %d\nPrivate key: %d\n", PUBLIC_KEY, PRIVATE_KEY);
        printf("\n1. Encrypt message\n2. Decrypt message\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter message to encrypt: ");
                scanf("%d", &message);
                encrypted_message = encrypt(message, PUBLIC_KEY);
                printf("Encrypted message: %d\n", encrypted_message);
                break;
            case 2:
                printf("Enter message to decrypt: ");
                scanf("%d", &encrypted_message);
                message = decrypt(encrypted_message, PRIVATE_KEY);
                printf("Decrypted message: %d\n", message);
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}