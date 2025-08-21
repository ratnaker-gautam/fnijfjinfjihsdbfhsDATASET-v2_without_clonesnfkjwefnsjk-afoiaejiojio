//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int encryption_mode;
} Cryptor;

void generate_key(Cryptor* cryptor) {
    char key[MAX_KEY_LENGTH];
    int key_length = 0;

    printf("Enter encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key_length = strlen(key);

    if (key_length > MAX_KEY_LENGTH) {
        printf("Error: Key is too long.\n");
        exit(1);
    }

    strncpy(cryptor->key, key, MAX_KEY_LENGTH);
    cryptor->key_length = key_length;
}

void encrypt_file(Cryptor* cryptor, FILE* input_file, FILE* output_file) {
    char input_buffer[MAX_FILE_SIZE];
    char output_buffer[MAX_FILE_SIZE];
    int input_buffer_length = 0;
    int output_buffer_length = 0;
    int key_index = 0;

    while (fgets(input_buffer, MAX_FILE_SIZE, input_file)!= NULL) {
        input_buffer_length = strlen(input_buffer);

        for (int i = 0; i < input_buffer_length; i++) {
            if (isalpha(input_buffer[i])) {
                output_buffer[output_buffer_length++] = (char) (input_buffer[i] + cryptor->key[key_index % cryptor->key_length]);
                key_index++;
            } else {
                output_buffer[output_buffer_length++] = input_buffer[i];
            }
        }

        if (output_buffer_length >= MAX_FILE_SIZE) {
            fwrite(output_buffer, 1, MAX_FILE_SIZE, output_file);
            output_buffer_length = 0;
        }
    }

    if (output_buffer_length > 0) {
        fwrite(output_buffer, 1, output_buffer_length, output_file);
    }
}

int main() {
    Cryptor cryptor;

    generate_key(&cryptor);

    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Input file not found.\n");
        exit(1);
    }

    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Output file could not be created.\n");
        exit(1);
    }

    encrypt_file(&cryptor, input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    return 0;
}