//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our super secret global variables!
struct KeyPair {
    int e;
    int n;
    int d;
};

// The jolly good cryptanalyst!
struct Cryptanalyst {
    int n;
    int e;
    int c;
};

// Our trusty function to generate a public key pair!
struct KeyPair generateKeyPair(int p, int q) {
    struct KeyPair keyPair;
    keyPair.n = p * q;
    keyPair.e = 3;  // Feel free to change this if you're feeling adventurous!
    keyPair.d = (1 + (keyPair.n / keyPair.e)) / 2;
    return keyPair;
}

// Our clever function to encrypt a message!
int encrypt(int m, struct KeyPair keyPair) {
    return (int) pow(m, keyPair.e) % keyPair.n;
}

// Our ingenious function to decrypt a message!
int decrypt(int c, struct KeyPair keyPair) {
    return (int) pow(c, keyPair.d) % keyPair.n;
}

// Our mischievous function to help the cryptanalyst crack the code!
struct Cryptanalyst crackCode(int c, int n, int e) {
    struct Cryptanalyst cryptanalyst;
    cryptanalyst.n = n;
    cryptanalyst.e = e;
    cryptanalyst.c = c;
    return cryptanalyst;
}

// Our clever function to attack the code!
int attack(struct Cryptanalyst cryptanalyst) {
    int p = 2;
    while (p * p <= cryptanalyst.n) {
        if (cryptanalyst.n % p == 0) {
            int q = cryptanalyst.n / p;
            int phi = (p - 1) * (q - 1);
            int d = 0;
            for (int i = 1; i < cryptanalyst.n; i++) {
                if ((cryptanalyst.e * i) % phi == 1) {
                    d = i;
                    break;
                }
            }
            return (int) pow(cryptanalyst.c, d) % cryptanalyst.n;
        }
        p++;
    }
    return -1;
}

int main() {
    // Let's generate a shiny new key pair for our jolly good friend, Bob!
    struct KeyPair bobKeyPair = generateKeyPair(7, 13);

    // Now, let's encrypt a secret message for Bob!
    int secretMessage = 42;
    int encryptedMessage = encrypt(secretMessage, bobKeyPair);

    // Oh no! Our mischievous cryptanalyst, Eve, has intercepted the encrypted message!
    struct Cryptanalyst eveCryptanalyst = crackCode(encryptedMessage, bobKeyPair.n, bobKeyPair.e);

    // But never fear! Bob can use his trusty private key to decrypt the message and keep his secret safe!
    int decryptedMessage = decrypt(encryptedMessage, bobKeyPair);

    // And just for kicks, let's see if Eve can crack the code using her fancy-pants attack!
    int crackedMessage = attack(eveCryptanalyst);

    // Let's see how we did!
    printf("Bob's encrypted message: %d\n", encryptedMessage);
    printf("Bob's decrypted message: %d\n", decryptedMessage);
    printf("Eve's cracked message: %d\n", crackedMessage);

    return 0;
}