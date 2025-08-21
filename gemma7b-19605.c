//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

int main() {

    // Secret message to be hidden
    char secret_msg[] = "This is a secret message";

    // Image file to use for embedding
    char image_file[] = "image.jpg";

    // Watermark message to be embedded
    char watermark_msg[] = "Secret message embedded!";

    // Embed secret message into the image
    steg_hide(secret_msg, image_file, watermark_msg);

    // Print confirmation message
    printf("Secret message hidden successfully!\n");

    return 0;
}

void steg_hide(char *secret_msg, char *image_file, char *watermark_msg) {

    // Open the image file
    FILE *image_fp = fopen(image_file, "r");

    // Allocate memory for the embedded message
    char *embedded_msg = malloc(strlen(secret_msg) + 1);

    // Read the image file into memory
    unsigned char *image_data = fread(embedded_msg, 1, image_size(image_file), image_fp);

    // Embed the secret message into the image data
    steg_embed(image_data, secret_msg, watermark_msg);

    // Write the modified image data to a new file
    FILE *output_fp = fopen("steg_image.jpg", "w");
    fwrite(image_data, 1, image_size(image_file), output_fp);
    fclose(output_fp);

    // Free the allocated memory
    free(embedded_msg);
}

int image_size(char *image_file) {

    // Calculate the size of the image file in bytes
    FILE *image_fp = fopen(image_file, "r");
    fseek(image_fp, 0L, SEEK_END);
    int image_size = ftell(image_fp);
    fclose(image_fp);

    return image_size;
}

void steg_embed(unsigned char *image_data, char *secret_msg, char *watermark_msg) {

    // Calculate the number of bytes in the secret message and watermark message
    int secret_msg_len = strlen(secret_msg) + 1;
    int watermark_msg_len = strlen(watermark_msg) + 1;

    // Embed the secret message and watermark message into the image data
    for (int i = 0; i < secret_msg_len; i++) {
        image_data[i] = (image_data[i] & 0xFC) | (secret_msg[i] & 0x03);
    }

    for (int i = 0; i < watermark_msg_len; i++) {
        image_data[i] = (image_data[i] & 0xFC) | (watermark_msg[i] & 0x03);
    }
}