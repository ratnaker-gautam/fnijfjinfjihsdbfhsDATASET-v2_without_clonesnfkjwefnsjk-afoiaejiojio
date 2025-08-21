//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 10000000

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char buffer[MAX_FILE_SIZE];
    int bytes_read = fread(buffer, sizeof(char), MAX_FILE_SIZE, file);
    fclose(file);

    if (bytes_read!= MAX_FILE_SIZE) {
        printf("Error reading file %s\n", argv[1]);
        return 1;
    }

    FILE *encrypted_file = fopen("encrypted.txt", "wb");
    if (encrypted_file == NULL) {
        printf("Error opening encrypted file\n");
        return 1;
    }

    int encrypted_bytes = 0;
    for (int i = 0; i < bytes_read; i++) {
        if (buffer[i] >= 65 && buffer[i] <= 90) {
            encrypted_bytes += 5;
        } else if (buffer[i] >= 97 && buffer[i] <= 122) {
            encrypted_bytes += 6;
        } else {
            encrypted_bytes += 7;
        }
        fwrite(&encrypted_bytes, sizeof(int), 1, encrypted_file);
        fwrite(&buffer[i], sizeof(char), 1, encrypted_file);
    }
    fclose(encrypted_file);

    printf("Encrypted file 'encrypted.txt' created successfully\n");
    return 0;
}