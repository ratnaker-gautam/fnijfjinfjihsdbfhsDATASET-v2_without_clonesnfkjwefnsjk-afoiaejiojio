//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_FILE_NAME_LENGTH 256
#define MAX_BUFFER_SIZE 1024

void encrypt_file(FILE *input_file, FILE *output_file, char *key) {
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;

    while (fread(buffer + buffer_size, 1, MAX_BUFFER_SIZE - buffer_size, input_file) > 0) {
        buffer_size += fread(buffer + buffer_size, 1, MAX_BUFFER_SIZE - buffer_size, input_file);
        int i, j;
        for (i = 0, j = 0; i < buffer_size; i++, j++) {
            if (j == strlen(key)) {
                j = 0;
            }
            buffer[i] ^= key[j];
        }
        fwrite(buffer, 1, buffer_size, output_file);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 5) {
        printf("Usage: %s input_file output_file key_file key\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    FILE *key_file = fopen(argv[3], "r");
    if (key_file == NULL) {
        printf("Error opening key file: %s\n", argv[3]);
        fclose(input_file);
        fclose(output_file);
        return 1;
    }

    char key[MAX_KEY_LENGTH];
    if (fgets(key, MAX_KEY_LENGTH, key_file) == NULL) {
        printf("Error reading key from file: %s\n", argv[3]);
        fclose(input_file);
        fclose(output_file);
        fclose(key_file);
        return 1;
    }

    encrypt_file(input_file, output_file, key);

    fclose(input_file);
    fclose(output_file);
    fclose(key_file);

    printf("File encrypted successfully.\n");
    return 0;
}