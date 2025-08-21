//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 25
#define BUFFER_SIZE 1024

char key[KEY_SIZE];

void generate_key() {
    time_t t;
    int i;

    time(&t);

    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (rand() % 26) + 'A';
    }

    key[KEY_SIZE] = '\0';
}

void encrypt_file(FILE *input, FILE *output) {
    char buffer[BUFFER_SIZE];
    int i;

    while (fgets(buffer, BUFFER_SIZE, input)) {
        for (i = 0; i < strlen(buffer); i++) {
            buffer[i] = (char) ((int) buffer[i] + key[(int) buffer[i] % KEY_SIZE]);
        }

        fputs(buffer, output);
    }
}

int main(int argc, char *argv[]) {
    int i;
    FILE *input, *output;

    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    generate_key();

    input = fopen(argv[1], "r");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }

    output = fopen(argv[2], "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }

    encrypt_file(input, output);

    fclose(input);
    fclose(output);

    printf("File encrypted with key: %s\n", key);

    for (i = 0; i < KEY_SIZE; i++) {
        putchar(key[i]);
    }
    putchar('\n');

    return 0;
}