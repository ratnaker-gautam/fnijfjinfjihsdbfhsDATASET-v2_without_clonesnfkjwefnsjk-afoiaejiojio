//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define KEY "conundrum"

void xor_bytes(unsigned char *data, unsigned char *key, size_t length) {
    for (size_t i = 0; i < length; ++i)
        data[i] ^= key[i % strlen(key)];
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "rb");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output = fopen(argv[2], "wb");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
        size_t i;
        for (i = 0; i < bytes_read; ++i) {
            if (isalpha(buffer[i])) {
                char c = buffer[i];
                if (isupper(c))
                    c = tolower(c) - 'a' + 'a' - 'a' + 'a' + 'a' + KEY[i % strlen(KEY)];
                else
                    c = tolower(c) + 'a' - 'a' + 'a' + 'a' + 'a' + KEY[i % strlen(KEY)];

                buffer[i] = c;
            }
        }

        fwrite(buffer, 1, bytes_read, output);
    }

    fclose(input);
    fclose(output);
    printf("The game is afoot! The recovered message has been saved to %s.\n", argv[2]);

    return 0;
}