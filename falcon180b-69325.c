//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
} EncryptionData;

void generate_key(EncryptionData *data) {
    char key[MAX_KEY_LENGTH];
    int i;

    // Generate a random key
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }

    // Copy the key to the encryption data
    strcpy(data->key, key);
}

void encrypt_message(EncryptionData *data) {
    int i, j;

    // Encrypt the message using the key
    for (i = 0, j = 0; i < strlen(data->message); i++) {
        if (isalpha(data->message[i])) {
            data->encrypted_message[j++] = (data->message[i] - 'a' + (int)data->key[i % strlen(data->key)] - 'a') % 26 + 'a';
        } else {
            data->encrypted_message[j++] = data->message[i];
        }
    }
    data->encrypted_message[j] = '\0';
}

void decrypt_message(EncryptionData *data) {
    int i, j;

    // Decrypt the message using the key
    for (i = 0, j = 0; i < strlen(data->encrypted_message); i++) {
        if (isalpha(data->encrypted_message[i])) {
            data->message[j++] = (data->encrypted_message[i] - 'a' - (int)data->key[i % strlen(data->key)] + 26) % 26 + 'a';
        } else {
            data->message[j++] = data->encrypted_message[i];
        }
    }
    data->message[j] = '\0';
}

int main() {
    EncryptionData data;
    int choice;

    // Generate a random key
    generate_key(&data);

    // Encrypt the message
    printf("Enter a message to encrypt: ");
    scanf("%s", data.message);
    encrypt_message(&data);

    // Encrypted message
    printf("Encrypted message: %s\n", data.encrypted_message);

    // Decrypt the message
    decrypt_message(&data);

    // Decrypted message
    printf("Decrypted message: %s\n", data.message);

    return 0;
}