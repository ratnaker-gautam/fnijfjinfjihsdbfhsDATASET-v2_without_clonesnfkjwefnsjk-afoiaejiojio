//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIGNATURES 10
#define BUF_SIZE 4096
#define FILE_NAME_SIZE 256

typedef struct {
    char signature[32];
    int length;
} Signature;

Signature signatures[MAX_SIGNATURES] = {
    {"JELLO", 7},
    {"MORPH", 5},
    {"TROJAN", 6},
    {"BACKDOOR", 8},
    {"VIRUS", 4},
    {"WORM", 4},
    {"SPYWARE", 6},
    {"ADWARE", 5},
    {"Ransomware", 9},
    {"Keylogger", 7}
};

void readFile(FILE *file, char *buffer, int size) {
    size_t bytesRead = fread(buffer, sizeof(char), size, file);
    if (bytesRead < size) {
        fclose(file);
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }
}

int compareSignatures(Signature signature, char *buffer, int length) {
    int i;
    for (i = 0; i < signature.length; i++) {
        if (signature.signature[i] != buffer[i]) {
            return 0;
        }
    }
    return 1;
}

int scanFile(char *filename) {
    FILE *file;
    char buffer[BUF_SIZE];
    int i;

    file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    readFile(file, buffer, BUF_SIZE);
    for (i = 0; i < MAX_SIGNATURES; i++) {
        if (compareSignatures(signatures[i], buffer, BUF_SIZE - 1)) {
            printf("Virus detected: %s\n", signatures[i].signature);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    if (scanFile(argv[1])) {
        return 1;
    }

    printf("File is clean.\n");
    return 0;
}