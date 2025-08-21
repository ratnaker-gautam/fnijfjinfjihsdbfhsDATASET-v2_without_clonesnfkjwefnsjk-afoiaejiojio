//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return 1;
    }

    char *input = argv[1];
    char *watermark = "This is a watermark";
    int watermark_length = strlen(watermark);
    int i;

    FILE *input_file = fopen(input, "rb");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", input);
        return 1;
    }

    FILE *output_file = fopen("watermarked.txt", "wb");
    if (output_file == NULL) {
        fprintf(stderr, "Error creating output file: watermarked.txt\n");
        fclose(input_file);
        return 1;
    }

    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), input_file))!= 0) {
        for (i = 0; i < bytes_read; i++) {
            if (isalpha(buffer[i])) {
                buffer[i] = toupper(buffer[i]);
            }
        }

        for (i = 0; i < watermark_length; i++) {
            if (buffer[i] == watermark[i]) {
                buffer[i] = '*';
            }
        }

        fwrite(buffer, sizeof(char), bytes_read, output_file);
    }

    fclose(input_file);
    fclose(output_file);
    return 0;
}