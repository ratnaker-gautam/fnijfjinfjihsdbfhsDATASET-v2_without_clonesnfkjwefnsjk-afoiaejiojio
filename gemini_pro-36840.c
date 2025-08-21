//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>

int main() {
    // Load the public key from a file
    FILE *publicKeyFile;
    if ((publicKeyFile = fopen("publicKey.pem", "r")) == NULL) {
        fprintf(stderr, "Error opening public key file\n");
        return 1;
    }
    RSA *publicKey = PEM_read_RSA_PUBKEY(publicKeyFile, NULL, NULL, NULL);
    fclose(publicKeyFile);

    // Get the message to encrypt from the user
    char message[1024];
    printf("Enter the message to encrypt: ");
    fgets(message, 1024, stdin);

    // Encrypt the message using the public key
    int encryptedMessageLength = RSA_size(publicKey);
    unsigned char encryptedMessage[encryptedMessageLength];
    if (RSA_public_encrypt(strlen(message), (unsigned char *)message, encryptedMessage, publicKey, RSA_PKCS1_OAEP_PADDING) != 1) {
        fprintf(stderr, "Error encrypting the message\n");
        RSA_free(publicKey);
        return 1;
    }

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < encryptedMessageLength; i++) {
        printf("%02X", encryptedMessage[i]);
    }
    printf("\n");

    // Decrypt the message using the private key
    FILE *privateKeyFile;
    if ((privateKeyFile = fopen("privateKey.pem", "r")) == NULL) {
        fprintf(stderr, "Error opening private key file\n");
        RSA_free(publicKey);
        return 1;
    }
    RSA *privateKey = PEM_read_RSAPrivateKey(privateKeyFile, NULL, NULL, NULL);
    fclose(privateKeyFile);

    // Decrypt the message using the private key
    unsigned char decryptedMessage[RSA_size(privateKey)];
    if (RSA_private_decrypt(encryptedMessageLength, encryptedMessage, decryptedMessage, privateKey, RSA_PKCS1_OAEP_PADDING) != 1) {
        fprintf(stderr, "Error decrypting the message\n");
        RSA_free(publicKey);
        RSA_free(privateKey);
        return 1;
    }

    // Print the decrypted message
    printf("Decrypted message: %s\n", decryptedMessage);

    // Free the RSA keys
    RSA_free(publicKey);
    RSA_free(privateKey);

    return 0;
}