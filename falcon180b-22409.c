//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 100
#define MAX_FILE_SIZE 1000000

// Function to encrypt the file using XOR operation
void encrypt_file(FILE *file, char *key) {
    int ch;
    while ((ch = fgetc(file))!= EOF) {
        fputc(ch ^ key[0], stdout);
        key++;
        if (key - (char *)malloc(MAX_KEY_SIZE) >= MAX_KEY_SIZE) {
            key = (char *)malloc(MAX_KEY_SIZE);
        }
    }
}

// Function to decrypt the file using XOR operation
void decrypt_file(FILE *file, char *key) {
    int ch;
    while ((ch = fgetc(file))!= EOF) {
        fputc(ch ^ key[0], stdout);
        key++;
        if (key - (char *)malloc(MAX_KEY_SIZE) >= MAX_KEY_SIZE) {
            key = (char *)malloc(MAX_KEY_SIZE);
        }
    }
}

// Function to generate a random key
void generate_key(char *key) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

int main() {
    char key[MAX_KEY_SIZE];
    generate_key(key);

    FILE *input_file, *output_file;
    input_file = fopen("input.txt", "r");
    output_file = fopen("output.txt", "w");

    if (input_file == NULL || output_file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    encrypt_file(input_file, key);

    fclose(input_file);
    fclose(output_file);

    return 0;
}