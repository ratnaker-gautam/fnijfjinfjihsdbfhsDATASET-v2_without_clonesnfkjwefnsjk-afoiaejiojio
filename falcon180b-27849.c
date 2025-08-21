//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error: unable to open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error: unable to open output file.\n");
        fclose(input_file);
        return 1;
    }

    char input_buffer[MAX_SIZE];
    char output_buffer[MAX_SIZE];
    int input_size = 0;
    int output_size = 0;

    srand(time(NULL));
    char key = rand() % 26 + 'a'; // generate a random key

    while (fread(input_buffer, 1, MAX_SIZE, input_file) > 0) {
        int input_buffer_size = strlen(input_buffer);
        for (int i = 0; i < input_buffer_size; i++) {
            char c = input_buffer[i];
            if (isalpha(c)) { // only encrypt alphabetic characters
                c = c + key;
                if (c > 'z') {
                    c = c - 26;
                }
            }
            output_buffer[output_size++] = c;
        }
        input_size += input_buffer_size;
    }

    fwrite(output_buffer, 1, output_size, output_file);
    fclose(input_file);
    fclose(output_file);

    printf("File encrypted successfully.\n");
    printf("Encrypted file size: %d bytes\n", output_size);

    return 0;
}