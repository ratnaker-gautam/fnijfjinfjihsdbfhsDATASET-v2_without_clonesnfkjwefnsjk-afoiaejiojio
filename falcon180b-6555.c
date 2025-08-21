//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define WATERMARK_SIZE 100
#define WATERMARK_VALUE 42

void generate_watermark(char *watermark) {
    srand(time(NULL));
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 26 + 'a';
    }
    watermark[WATERMARK_SIZE] = '\0';
}

int main() {
    char watermark[WATERMARK_SIZE + 1];
    generate_watermark(watermark);

    printf("Watermark: %s\n", watermark);

    FILE *input_file = fopen("input.txt", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen("output.txt", "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char input_buffer[1024];
    char output_buffer[1024];
    int watermark_index = 0;

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        int input_buffer_length = strlen(input_buffer);
        int watermark_length = strlen(watermark);

        if (input_buffer_length > watermark_length) {
            strncpy(output_buffer, input_buffer, watermark_length);
            strncpy(output_buffer + watermark_length, watermark, watermark_length);
            strcat(output_buffer, input_buffer + watermark_length);
        } else {
            strncpy(output_buffer, input_buffer, input_buffer_length);
            watermark_index = input_buffer_length - watermark_length + 1;
        }

        fwrite(output_buffer, sizeof(char), strlen(output_buffer), output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}