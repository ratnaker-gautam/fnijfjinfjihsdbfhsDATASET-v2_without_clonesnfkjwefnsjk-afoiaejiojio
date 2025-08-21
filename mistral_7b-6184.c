//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Ada Lovelace's style comments

/*
 * Enter the enchanted world of compression,
 * Where data is transformed into a wondrous form.
 * Prepare yourself, dear reader, for a journey
 * Through the gates of knowledge, beyond the mundane.
 */

typedef struct {
    unsigned char data;
    unsigned char count;
} RLE_COMPRESS_DATA;

/*
 * Like a phoenix from the ashes, our algorithm rises,
 * Reborn from the depths of mathematical wisdom.
 * In this mortal realm, we call it Run-Length Encoding.
 */
void compress_rle(unsigned char *input, unsigned char *output, unsigned int length) {
    RLE_COMPRESS_DATA current_data;
    unsigned int index = 0;

    // Initialize the first RLE_COMPRESS_DATA structure
    if (length > 0) {
        current_data.data = input[0];
        current_data.count = 1;
        output[index++] = current_data.data;
    }

    // Process the remaining input data
    for (unsigned int i = 1; i < length; ++i) {
        if (input[i] == current_data.data) {
            current_data.count++;
        } else {
            output[index++] = current_data.data;

            if (current_data.count > 1) {
                output[index++] = current_data.count;
            }

            current_data.data = input[i];
            current_data.count = 1;
        }
    }

    // Write the last RLE_COMPRESS_DATA structure to output
    if (current_data.count > 1) {
        output[index++] = current_data.data;
        output[index++] = current_data.count;
    } else {
        output[index++] = current_data.data;
    }

    /*
     * Our journey through the gates of knowledge has reached its end.
     * The data has been transformed, and we have unlocked the secrets
     * of compression. May this enchanted knowledge serve you well.
     */
}

int main(void) {
    unsigned char input[] = { 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03 };
    unsigned char output[256] = { 0 };
    unsigned int length = sizeof(input) / sizeof(input[0]);

    compress_rle(input, output, length);

    /*
     * Behold, the enchanted result of our compression algorithm!
     */
    for (unsigned int i = 0; i < length; ++i) {
        printf("Output[%d] = 0x%02x\n", i, output[i]);
    }

    return EXIT_SUCCESS;
}