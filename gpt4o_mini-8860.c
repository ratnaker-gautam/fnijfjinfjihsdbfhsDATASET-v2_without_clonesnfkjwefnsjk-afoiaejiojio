//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to hold a user's RSA keys
typedef struct {
    long int n;      // modulus
    long int e;      // public exponent
    long int d;      // private exponent
} UserKeys;

// Function declarations
void generateKeys(UserKeys *user, long int p, long int q);
long int gcd(long int a, long int b);
long int modInverse(long int a, long int m);
long int power(long int base, long int exp, long int mod);
char* encrypt(char *message, long int e, long int n);
char* decrypt(char *ciphertext, long int d, long int n);

int main() {
    UserKeys user1, user2;
    long int p1 = 61, q1 = 53; // Prime numbers for user1
    long int p2 = 47, q2 = 59; // Prime numbers for user2

    // Generate keys for user1
    generateKeys(&user1, p1, q1);
    printf("User1 - Public Key: (n: %ld, e: %ld)\n", user1.n, user1.e);
    printf("User1 - Private Key: (n: %ld, d: %ld)\n\n", user1.n, user1.d);

    // Generate keys for user2
    generateKeys(&user2, p2, q2);
    printf("User2 - Public Key: (n: %ld, e: %ld)\n", user2.n, user2.e);
    printf("User2 - Private Key: (n: %ld, d: %ld)\n\n", user2.n, user2.d);

    // Simulation of sending a message
    char message[100], *encryptedMessage, *decryptedMessage;

    printf("Enter a message for User2: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline character

    // User1 encrypts the message for User2
    encryptedMessage = encrypt(message, user1.e, user1.n);
    printf("User1 sends (encrypted): %s\n", encryptedMessage);

    // User2 decrypts the received message
    decryptedMessage = decrypt(encryptedMessage, user2.d, user2.n);
    printf("User2 received (decrypted): %s\n", decryptedMessage);

    // Free allocated memory
    free(encryptedMessage);
    free(decryptedMessage);

    return 0;
}

// Function to generate RSA keys
void generateKeys(UserKeys *user, long int p, long int q) {
    user->n = p * q;
    long int phi = (p - 1) * (q - 1);

    user->e = 3; // Choosing a small e for simplicity
    while (gcd(user->e, phi) != 1) {
        user->e++;
    }

    user->d = modInverse(user->e, phi);
}

// Function to compute gcd
long int gcd(long int a, long int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// Function to calculate modular inverse
long int modInverse(long int a, long int m) {
    a = a % m;
    for (long int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return 0;
}

// Function to perform modular exponentiation
long int power(long int base, long int exp, long int mod) {
    long int result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) // If exp is odd
            result = (result * base) % mod;
        exp = exp >> 1; // exp = exp / 2
        base = (base * base) % mod;
    }
    return result;
}

// Function to encrypt a message
char* encrypt(char *message, long int e, long int n) {
    size_t len = strlen(message);
    char *ciphertext = malloc(len * sizeof(long int) + 1);
    // Encrypt each character
    for (size_t i = 0; i < len; i++) {
        long int encryptedChar = power((long int)message[i], e, n);
        sprintf(ciphertext + i * sizeof(long int), "%ld ", encryptedChar);
    }
    return ciphertext;
}

// Function to decrypt ciphertext
char* decrypt(char *ciphertext, long int d, long int n) {
    char *decryptedMessage = malloc(strlen(ciphertext) / sizeof(long int) + 1);
    long int encryptedChar;
    size_t index = 0;

    // Decrypt each encrypted character
    char *token = strtok(ciphertext, " ");
    while (token != NULL) {
        encryptedChar = atol(token);
        decryptedMessage[index++] = (char)power(encryptedChar, d, n);
        token = strtok(NULL, " ");
    }
    decryptedMessage[index] = '\0'; // Null terminate the string
    return decryptedMessage;
}