//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10MB
#define HASH_TABLE_SIZE 10000

typedef struct {
    char fileName[100];
    unsigned char hash[16];
} FileInfo;

void generateHash(unsigned char *data, unsigned char *hash) {
    int i;
    for (i = 0; i < 16; i++) {
        unsigned char c = 0;
        int j;
        for (j = 0; j < 4; j++) {
            c += data[i * 4 + j];
            data[i * 4 + j] = data[i * 4 + j] ^ c;
        }
        hash[i] = c;
    }
}

void readFile(FILE *fp, unsigned char *buffer) {
    size_t bytesRead = fread(buffer, 1, MAX_FILE_SIZE, fp);
    if (bytesRead == 0) {
        perror("Error reading file");
        exit(1);
    }
}

void printFileInfo(FileInfo file) {
    printf("File: %s, Hash: ", file.fileName);
    int i;
    for (i = 0; i < 16; i++) {
        printf("%02x", file.hash[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    FileInfo hashTable[HASH_TABLE_SIZE];

    int i;
    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        strcpy(hashTable[i].fileName, "UnknownFile");
        for (int j = 0; j < 16; j++) {
            hashTable[i].hash[j] = rand() % 256;
        }
    }

    char fileName[100];
    printf("My beloved, let us scan the files in our system\n");
    while (1) {
        printf("Enter file name to scan: ");
        scanf("%s", fileName);

        FILE *fp = fopen(fileName, "rb");
        if (fp == NULL) {
            printf("File %s not found\n", fileName);
            continue;
        }

        unsigned char buffer[MAX_FILE_SIZE];
        readFile(fp, buffer);
        fclose(fp);

        unsigned char fileHash[16];
        generateHash(buffer, fileHash);

        int index = 0;
        for (index = 0; index < HASH_TABLE_SIZE; index++) {
            if (memcmp(hashTable[index].hash, fileHash, 16) == 0) {
                printFileInfo(hashTable[index]);
                printf("My dear, this file is known to us, its name is: %s\n", hashTable[index].fileName);
                break;
            }
        }

        if (index == HASH_TABLE_SIZE) {
            printf("My beloved, this file is new to us, let us add it to our collection\n");
            strcpy(hashTable[index].fileName, fileName);
        }
    }

    return 0;
}