//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_SIZE 100
#define MAX_FILENAME_SIZE 50

void encode(unsigned char* secret, int secret_size, unsigned char* cover, int cover_size) {
    int i, j;
    unsigned char temp;

    for (i = 0; i < cover_size; i++) {
        for (j = 0; j < secret_size; j++) {
            if (secret[j] == 0) {
                cover[i] ^= 1;
            }
        }
    }
}

void decode(unsigned char* cover, int cover_size) {
    int i, j;
    unsigned char temp;

    for (i = 0; i < cover_size; i++) {
        for (j = 0; j < cover_size; j++) {
            if (cover[i] == 1) {
                cover[i] ^= 1;
            }
        }
    }
}

int main() {
    char filename[MAX_FILENAME_SIZE] = "stego_image.png";
    unsigned char secret[MAX_DATA_SIZE] = "This is a secret message.";
    unsigned char cover[MAX_DATA_SIZE];
    int cover_size, secret_size;

    // Read the cover image
    FILE *fp = fopen(filename, "rb");
    fseek(fp, 0, SEEK_END);
    cover_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    fread(cover, 1, cover_size, fp);
    fclose(fp);

    // Encode the secret message into the cover image
    encode(secret, strlen(secret), cover, cover_size);

    // Write the modified cover image to a new file
    fp = fopen("stego_image_encoded.png", "wb");
    fwrite(cover, 1, cover_size, fp);
    fclose(fp);

    // Decode the secret message from the encoded cover image
    fp = fopen("stego_image_encoded.png", "rb");
    fread(cover, 1, cover_size, fp);
    decode(cover, cover_size);

    // Print the decoded secret message
    printf("Decoded secret message: %s\n", cover);

    // Clean up
    free(secret);
    free(cover);

    return 0;
}