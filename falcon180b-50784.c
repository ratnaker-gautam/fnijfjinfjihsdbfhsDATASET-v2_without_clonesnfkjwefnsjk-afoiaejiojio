//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} encryption_key_t;

int generate_key(encryption_key_t* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int charset_length = strlen(charset);

    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key->key[i] = charset[rand() % charset_length];
    }
    key->key_length = MAX_KEY_LENGTH;

    return 1;
}

int encrypt_file(FILE* input_file, FILE* output_file, encryption_key_t* key) {
    char input_buffer[MAX_FILE_SIZE];
    char output_buffer[MAX_FILE_SIZE];

    while (fgets(input_buffer, MAX_FILE_SIZE, input_file)!= NULL) {
        int input_buffer_length = strlen(input_buffer);
        int output_buffer_length = 0;

        for (int i = 0; i < input_buffer_length; i++) {
            char input_char = input_buffer[i];
            char key_char = key->key[i % key->key_length];

            if (isupper(input_char)) {
                output_buffer[output_buffer_length++] = (key_char - 'A' + 'a');
            } else if (islower(input_char)) {
                output_buffer[output_buffer_length++] = (key_char - 'a' + 'A');
            } else {
                output_buffer[output_buffer_length++] = input_char;
            }
        }

        output_buffer[output_buffer_length] = '\0';
        fputs(output_buffer, output_file);
    }

    return 1;
}

int main() {
    encryption_key_t key;

    if (generate_key(&key) == 0) {
        printf("Error: Failed to generate encryption key.\n");
        return 1;
    }

    printf("Encryption key: %s\n", key.key);

    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Failed to open input file.\n");
        return 1;
    }

    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Failed to open output file.\n");
        return 1;
    }

    encrypt_file(input_file, output_file, &key);

    fclose(input_file);
    fclose(output_file);

    printf("File encryption completed successfully.\n");

    return 0;
}