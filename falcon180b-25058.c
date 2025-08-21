//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define THRESHOLD 10
#define KEY "ROMEO_AND_JULIET"

int main() {
    FILE *input_file, *output_file;
    char input_filename[100], output_filename[100];
    int i, j, k, x, y, value;
    unsigned char pixel;
    char *key = KEY;
    char watermark_message[] = "ROMEO LOVES JULIET";
    int watermark_message_length = strlen(watermark_message);

    // Open input and output files
    printf("Enter input file name: ");
    scanf("%s", input_filename);
    input_file = fopen(input_filename, "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    sprintf(output_filename, "%s_watermarked", input_filename);
    output_file = fopen(output_filename, "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    // Load input image
    printf("Loading input image...\n");
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fread(&pixel, sizeof(unsigned char), 1, input_file);
            if (pixel > THRESHOLD) {
                value = (int) round(pow(pixel, 2.0));
            } else {
                value = 0;
            }
            fwrite(&value, sizeof(int), 1, output_file);
        }
    }

    // Embed watermark
    printf("Embedding watermark...\n");
    k = 0;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fread(&value, sizeof(int), 1, output_file);
            if (value > THRESHOLD) {
                for (i = 0; i < watermark_message_length; i++) {
                    if (watermark_message[i] == '1') {
                        value += key[k];
                        k = (k + 1) % strlen(key);
                    }
                }
            }
            fwrite(&value, sizeof(int), 1, output_file);
        }
    }

    // Save watermarked image
    printf("Saving watermarked image...\n");
    fclose(input_file);
    fclose(output_file);

    return 0;
}