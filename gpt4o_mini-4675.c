//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MSG_LENGTH 256
#define MAX_KEY_LENGTH 128

// Structure for representing a romantic message
typedef struct {
    char content[MAX_MSG_LENGTH];
} Message;

// Structure for the key pair
typedef struct {
    char publicKey[MAX_KEY_LENGTH];
    char privateKey[MAX_KEY_LENGTH];
} KeyPair;

// Function to generate a simple public/private key pair
KeyPair generateKeyPair() {
    KeyPair keys;
    snprintf(keys.publicKey, MAX_KEY_LENGTH, "PublicKey_%d", rand() % 1000);
    snprintf(keys.privateKey, MAX_KEY_LENGTH, "PrivateKey_%d", rand() % 1000);
    return keys;
}

// Function to encrypt the message using a simple method
void encryptMessage(const Message *msg, const char *publicKey, char *encryptedMsg) {
    snprintf(encryptedMsg, MAX_MSG_LENGTH, "Encrypted(%s with %s)", msg->content, publicKey);
}

// Function to decrypt the message using a simple method
void decryptMessage(const char *encryptedMsg, const char *privateKey, char *decryptedMsg) {
    snprintf(decryptedMsg, MAX_MSG_LENGTH, "Decrypted(%s using %s)", encryptedMsg + 10, privateKey);
}

// Function to present the poetic encounter of lovebirds
void romanticEncounter(const char *romeo, const char *juliet, const Message *msg) {
    printf("%s, the brave lover, sendeth a message to %s:\n", romeo, juliet);
    printf("\"%s\"\n", msg->content);
    printf("Alas! 'Tis a world filled with shadows, must it be protected!\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Lovebirds, Romeo and Juliet
    const char *romeo = "Romeo";
    const char *juliet = "Juliet";

    // The romantic message
    Message loveMessage;
    snprintf(loveMessage.content, MAX_MSG_LENGTH, "O, my dearest Juliet, thou art the sun!");

    // They seal their love with a key
    KeyPair keys = generateKeyPair();
    char encryptedMessage[MAX_MSG_LENGTH];
    char decryptedMessage[MAX_MSG_LENGTH];

    // Romeo sends the encrypted message
    romanticEncounter(romeo, juliet, &loveMessage);
    encryptMessage(&loveMessage, keys.publicKey, encryptedMessage);
    printf("As the night whispers, the message turns to: %s\n", encryptedMessage);

    // Juliet receives and decrypts the message
    printf("Juliet, in her chamber, decrypts the ardent words...\n");
    decryptMessage(encryptedMessage, keys.privateKey, decryptedMessage);
    printf("Verily, Juliet doth hear: %s\n", decryptedMessage);

    printf("Thus their love, sealed in encryption, dwell for eternity.\n");

    return 0;
}