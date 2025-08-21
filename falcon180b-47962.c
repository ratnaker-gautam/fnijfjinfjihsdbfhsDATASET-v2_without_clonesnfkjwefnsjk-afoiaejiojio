//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    char key[100];
    int keylen;
} Key;

void generateKey(Key* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charsetlen = strlen(charset);
    int i;

    for (i = 0; i < 100; i++) {
        key->key[i] = charset[rand() % charsetlen];
    }
    key->keylen = 100;
}

void encryptFile(char* inputFile, char* outputFile, Key* key) {
    FILE* input = fopen(inputFile, "rb");
    FILE* output = fopen(outputFile, "wb");

    if (input == NULL || output == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    int ch;
    int i;

    while ((ch = fgetc(input))!= EOF) {
        int keyIndex = ch % key->keylen;
        ch = (ch + key->key[keyIndex]) % 256;
        fputc(ch, output);
    }

    fclose(input);
    fclose(output);
}

void decryptFile(char* inputFile, char* outputFile, Key* key) {
    FILE* input = fopen(inputFile, "rb");
    FILE* output = fopen(outputFile, "wb");

    if (input == NULL || output == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    int ch;
    int i;

    while ((ch = fgetc(input))!= EOF) {
        int keyIndex = ch % key->keylen;
        ch = (ch - key->key[keyIndex]) % 256;
        if (ch < 0) {
            ch += 256;
        }
        fputc(ch, output);
    }

    fclose(input);
    fclose(output);
}

int main() {
    Key key;
    generateKey(&key);

    printf("Key: %s\n", key.key);

    char inputFile[100] = "input.txt";
    char outputFile[100] = "output.txt";

    encryptFile(inputFile, outputFile, &key);
    printf("File encrypted successfully\n");

    decryptFile(outputFile, inputFile, &key);
    printf("File decrypted successfully\n");

    return 0;
}