//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BUF_SIZE 256

void generate_key() {
    srand(time(NULL));
    char key[KEY_SIZE] = {0};
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = (char)(rand() % ('z' - 'a' + 1) + 'a');
    }
}

void encrypt_file(const char* input_file, const char* output_file) {
    FILE *input, *output;
    char buffer[BUF_SIZE];

    input = fopen(input_file, "r");
    if (input == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", input_file);
        return;
    }

    output = fopen(output_file, "w");
    if (output == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", output_file);
        fclose(input);
        return;
    }

    char key[KEY_SIZE] = {0};
    generate_key();

    while (fgets(buffer, BUF_SIZE, input)!= NULL) {
        int i;
        for (i = 0; i < strlen(buffer); i++) {
            buffer[i] = (char)((buffer[i] - 'a' + key[i % KEY_SIZE] - 'a') % 26 + 'a');
        }
        fputs(buffer, output);
    }

    fclose(input);
    fclose(output);
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        fprintf(stderr, "Usage: %s input_file output_file key\n", argv[0]);
        return 1;
    }

    encrypt_file(argv[1], argv[2]);

    return 0;
}