//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: innovative
/* A tale of bits and bytes, where compression reigns supreme */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A magical wand to wave over our byte sequences */
unsigned char *compress(unsigned char *input, size_t *input_size, size_t *output_size) {
    unsigned char *output = malloc(*input_size);
    *output_size = 0;

    for (size_t i = 0; i < *input_size;) {
        // Count consecutive identical bytes in the input
        size_t count = 1;
        while (i + 1 < *input_size && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Encode the byte and its repetition count
        if (count < 3) {
            for (size_t j = 0; j < count; j++) {
                output[(*output_size)++] = input[i];
            }
        } else {
            output[(*output_size)++] = count - 3;
            output[(*output_size)++] = input[i];
        }

        i++;
    }

    return output;
}

/* Unraveling the compressed tale */
unsigned char *decompress(unsigned char *input, size_t *input_size, size_t *output_size) {
    unsigned char *output = malloc(*input_size * 2);
    *output_size = 0;

    for (size_t i = 0; i < *input_size;) {
        // Check if the byte represents a repetition count
        if (input[i] >= 3) {
            size_t count = input[i] + 3;
            for (size_t j = 0; j < count; j++) {
                output[(*output_size)++] = input[i + 1];
            }
            i += 2;
        } else {
            // Otherwise, output the byte as is
            output[(*output_size)++] = input[i];
            i++;
        }
    }

    return output;
}

int main() {
    // A message to encode in all its glory
    unsigned char input[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Cras eget eros lacus. Aliquam eget gravida mauris. Sed vel leo semper, tempor lectus sed, pellentesque tellus. Quisque vehicula malesuada odio, in maximus quam mollis non.";
    size_t input_size = strlen((char *)input);

    printf("Original Message:\n%s\n\n", input);

    // Invoking the powers of compression
    size_t compressed_size;
    unsigned char *compressed = compress(input, &input_size, &compressed_size);
    printf("Compressed Output:\n");
    for (size_t i = 0; i < compressed_size; i++) {
        printf("%2x ", compressed[i]);
    }
    putchar('\n');
    putchar('\n');

    // Releasing the original message
    free(compressed);

    // Unfurling the compressed secrets
    size_t decompressed_size;
    unsigned char *decompressed = decompress(compressed, &compressed_size, &decompressed_size);
    printf("Decompressed Message:\n%s\n", decompressed);

    // Cleaning up our byte havens
    free(decompressed);

    return 0;
}