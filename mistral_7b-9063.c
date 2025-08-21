//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 27
#define MAX_FILE_SIZE 1024 * 1024 * 10

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("Error opening input file.");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        perror("Error opening output file.");
        fclose(input_file);
        return 1;
    }

    char key[KEY_SIZE];
    for (int i = 0; i < KEY_SIZE; ++i) {
        key[i] = 'A' + i;
    }

    char buffer[MAX_FILE_SIZE];
    int read_bytes;

    while ((read_bytes = fread(buffer, sizeof(char), MAX_FILE_SIZE, input_file)) > 0) {
        for (int i = 0; i < read_bytes; ++i) {
            if (isalpha(buffer[i])) {
                buffer[i] = (isupper(buffer[i]) ? toupper(buffer[i] + (key[buffer[i] - 'A'] + KEY_SIZE) % KEY_SIZE) : tolower(buffer[i] + (key[buffer[i] - 'a'] + KEY_SIZE) % KEY_SIZE));
            }
        }

        fwrite(buffer, sizeof(char), read_bytes, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    printf("File encrypted successfully!\n");

    return 0;
}