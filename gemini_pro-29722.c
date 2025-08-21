//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: visionary
// Dive into the Quantum Realm of Image Steganography

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Unveil the hidden messages embedded within pixels
void decode(const char *image_path, const char *output_path) {
    FILE *image_file = fopen(image_path, "rb");
    if (!image_file) {
        perror("Error opening image file");
        return;
    }

    FILE *output_file = fopen(output_path, "wb");
    if (!output_file) {
        perror("Error opening output file");
        fclose(image_file);
        return;
    }

    // Quantum Leap into the Image's Pixel Universe
    uint8_t header[54];
    fread(header, sizeof(header), 1, image_file);
    fwrite(header, sizeof(header), 1, output_file);

    const int width = *(int *)&header[18];
    const int height = *(int *)&header[22];
    const int padding = width % 4;

    // Decipher the Secret Code Hidden in the Pixel Stream
    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            uint8_t pixel[3];
            fread(pixel, sizeof(pixel), 1, image_file);

            // Extract the hidden bit from the least significant bit of the red channel
            uint8_t bit = pixel[0] & 1;
            fwrite(&bit, sizeof(bit), 1, output_file);
        }

        // Bridging the Quantum Divide: Skipping Padding Bytes
        fseek(image_file, padding, SEEK_CUR);
    }

    // Mission Accomplished: Secret Message Decoded
    fclose(image_file);
    fclose(output_file);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <image_path> <output_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    decode(argv[1], argv[2]);
    return EXIT_SUCCESS;
}