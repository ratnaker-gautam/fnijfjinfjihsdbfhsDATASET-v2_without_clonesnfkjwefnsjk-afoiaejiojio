//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The heart of our gratitude-filled encryption
char * encrypt(char *plaintext, char *key) {
    char *ciphertext = malloc(strlen(plaintext) + 1);
    int key_len = strlen(key);
    int j = 0;
    for (int i = 0; plaintext[i] != '\0'; i++) {
        ciphertext[i] = plaintext[i] ^ key[j];
        j = (j + 1) % key_len;
    }
    ciphertext[strlen(plaintext)] = '\0';
    return ciphertext;
}

// Let's not forget about decryption too!
char * decrypt(char *ciphertext, char *key) {
    char *plaintext = malloc(strlen(ciphertext) + 1);
    int key_len = strlen(key);
    int j = 0;
    for (int i = 0; ciphertext[i] != '\0'; i++) {
        plaintext[i] = ciphertext[i] ^ key[j];
        j = (j + 1) % key_len;
    }
    plaintext[strlen(ciphertext)] = '\0';
    return plaintext;
}

// A special touch: encrypt a file with a key from another file
void file_encrypt(char *plaintext_filename, char *key_filename, char *ciphertext_filename) {
    FILE *plaintext_file = fopen(plaintext_filename, "r");
    if (plaintext_file == NULL) {
        printf("Couldn't open plaintext file %s\n", plaintext_filename);
        exit(1);
    }
    FILE *key_file = fopen(key_filename, "r");
    if (key_file == NULL) {
        printf("Couldn't open key file %s\n", key_filename);
        exit(1);
    }
    FILE *ciphertext_file = fopen(ciphertext_filename, "w");
    if (ciphertext_file == NULL) {
        printf("Couldn't open ciphertext file %s\n", ciphertext_filename);
        exit(1);
    }
    char *plaintext = malloc(1024);
    char *key = malloc(1024);
    while (fgets(plaintext, 1024, plaintext_file) != NULL) {
        fgets(key, 1024, key_file);
        char *ciphertext = encrypt(plaintext, key);
        fprintf(ciphertext_file, "%s", ciphertext);
        free(ciphertext);
    }
    free(plaintext);
    free(key);
    fclose(plaintext_file);
    fclose(key_file);
    fclose(ciphertext_file);
}

// And of course, decrypting a file with a key from another file
void file_decrypt(char *ciphertext_filename, char *key_filename, char *plaintext_filename) {
    FILE *ciphertext_file = fopen(ciphertext_filename, "r");
    if (ciphertext_file == NULL) {
        printf("Couldn't open ciphertext file %s\n", ciphertext_filename);
        exit(1);
    }
    FILE *key_file = fopen(key_filename, "r");
    if (key_file == NULL) {
        printf("Couldn't open key file %s\n", key_filename);
        exit(1);
    }
    FILE *plaintext_file = fopen(plaintext_filename, "w");
    if (plaintext_file == NULL) {
        printf("Couldn't open plaintext file %s\n", plaintext_filename);
        exit(1);
    }
    char *ciphertext = malloc(1024);
    char *key = malloc(1024);
    while (fgets(ciphertext, 1024, ciphertext_file) != NULL) {
        fgets(key, 1024, key_file);
        char *plaintext = decrypt(ciphertext, key);
        fprintf(plaintext_file, "%s", plaintext);
        free(plaintext);
    }
    free(ciphertext);
    free(key);
    fclose(ciphertext_file);
    fclose(key_file);
    fclose(plaintext_file);
}

int main() {
    // Let's encrypt and decrypt a message with a key
    char *plaintext = "I am grateful for this encryption journey!";
    char *key = "gratitude";
    char *ciphertext = encrypt(plaintext, key);
    printf("Ciphertext: %s\n", ciphertext);
    char *decrypted_plaintext = decrypt(ciphertext, key);
    printf("Decrypted plaintext: %s\n", decrypted_plaintext);

    // Now let's encrypt and decrypt a file with a key from another file
    char *plaintext_filename = "plaintext.txt";
    char *key_filename = "key.txt";
    char *ciphertext_filename = "ciphertext.txt";
    file_encrypt(plaintext_filename, key_filename, ciphertext_filename);
    file_decrypt(ciphertext_filename, key_filename, "decrypted_plaintext.txt");

    // A grateful message to end our journey
    printf("May this encryption bring forth joy and fulfillment in your projects!\n");

    return 0;
}