//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char key[26];
    int shift;
} EncryptorKey;

void generateKey(EncryptorKey* key) {
    int i;
    for (i = 0; i < 26; i++) {
        key->key[i] = 'A' + i;
    }
    key->shift = 3;
}

void printKey(EncryptorKey key) {
    int i;
    printf("Key: ");
    for (i = 0; i < 26; i++) {
        printf("%c ", key.key[i]);
    }
    printf("\nShift: %d\n", key.shift);
}

void encryptFile(const char* inputFile, const EncryptorKey key, const char* outputFile) {
    FILE* input = fopen(inputFile, "rb");
    FILE* output = fopen(outputFile, "wb");

    char byte;
    while ((byte = fgetc(input)) != EOF) {
        if (byte >= 'A' && byte <= 'Z') {
            byte = ((byte - 'A' + key.shift) % 26) + 'A';
        }
        fputc(byte, output);
    }

    fclose(input);
    fclose(output);
}

int main() {
    EncryptorKey key;
    generateKey(&key);
    printKey(key);

    char inputFile[] = "input.txt";
    char outputFile[] = "output.txt";
    encryptFile(inputFile, key, outputFile);

    return 0;
}