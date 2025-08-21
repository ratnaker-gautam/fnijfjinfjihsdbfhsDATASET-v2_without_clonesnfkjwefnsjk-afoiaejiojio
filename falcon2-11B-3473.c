//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 32
#define FILE_NAME_LENGTH 64

int main() {
    char* key = (char*)malloc(KEY_LENGTH);
    if (key == NULL) {
        printf("Memory allocation error\n");
        return 1;
    }
    memset(key, 0, KEY_LENGTH);

    char* file_name = (char*)malloc(FILE_NAME_LENGTH);
    if (file_name == NULL) {
        free(key);
        printf("Memory allocation error\n");
        return 1;
    }
    memset(file_name, 0, FILE_NAME_LENGTH);

    printf("Enter the key to encrypt the file:\n");
    fgets(key, KEY_LENGTH, stdin);

    printf("Enter the name of the file to encrypt:\n");
    fgets(file_name, FILE_NAME_LENGTH, stdin);

    FILE* input_file = fopen(file_name, "rb");
    if (input_file == NULL) {
        free(key);
        free(file_name);
        printf("File not found\n");
        return 1;
    }

    FILE* output_file = fopen(file_name, "wb");
    if (output_file == NULL) {
        fclose(input_file);
        free(key);
        free(file_name);
        printf("Output file could not be created\n");
        return 1;
    }

    int data_length = 0;
    unsigned char buffer[1024];
    while (fread(buffer, sizeof(unsigned char), 1024, input_file) > 0) {
        for (int i = 0; i < 32; i++) {
            unsigned char key_byte = key[i];
            unsigned char buffer_byte = buffer[i];
            buffer_byte ^= key_byte;
        }
        fwrite(buffer, sizeof(unsigned char), 1024, output_file);
        data_length += 1024;
    }

    fclose(input_file);
    fclose(output_file);
    free(key);
    free(file_name);

    printf("Encryption completed. Data length: %d bytes\n", data_length);

    return 0;
}