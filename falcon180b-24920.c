//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
} Key;

void generate_key(Key *key) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key->key[i] = rand() % 26 + 'a';
    }
    key->key_size = MAX_KEY_SIZE;
}

void encrypt_file(FILE *input_file, FILE *output_file, Key *key) {
    char input_buffer[MAX_FILE_SIZE];
    char output_buffer[MAX_FILE_SIZE];
    int input_buffer_size = 0;
    int output_buffer_size = 0;

    while (fread(input_buffer + input_buffer_size, 1, MAX_FILE_SIZE - input_buffer_size, input_file) > 0) {
        input_buffer_size += fread(input_buffer + input_buffer_size, 1, MAX_FILE_SIZE - input_buffer_size, input_file);
    }

    input_buffer[input_buffer_size] = '\0';

    for (int i = 0; i < input_buffer_size; i++) {
        if (isalpha(input_buffer[i])) {
            output_buffer[output_buffer_size++] = (input_buffer[i] - 'a' + key->key[i % key->key_size]) % 26 + 'a';
        } else {
            output_buffer[output_buffer_size++] = input_buffer[i];
        }
    }

    output_buffer[output_buffer_size] = '\0';

    fwrite(output_buffer, 1, output_buffer_size, output_file);
}

int main() {
    Key key;
    generate_key(&key);

    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    encrypt_file(input_file, output_file, &key);

    fclose(input_file);
    fclose(output_file);

    printf("File encrypted successfully.\n");
    return 0;
}