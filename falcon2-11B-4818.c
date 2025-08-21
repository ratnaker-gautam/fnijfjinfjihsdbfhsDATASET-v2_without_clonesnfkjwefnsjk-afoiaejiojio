//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encode(char *image, char *message, int length) {
    int width, height, stride;
    unsigned char *data;
    unsigned char *decrypted;

    width = height = 0;
    stride = 0;
    data = NULL;
    decrypted = NULL;

    // Read the image file
    FILE *file = fopen(image, "rb");
    if (!file) {
        printf("Error: Unable to open image file.\n");
        return;
    }

    // Get image dimensions and create a buffer to hold the image data
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    data = (unsigned char*)malloc(size);
    if (!data) {
        printf("Error: Failed to allocate memory for image data.\n");
        fclose(file);
        return;
    }

    fread(data, 1, size, file);
    fclose(file);

    // Decrypt the message
    decrypted = (unsigned char*)malloc(length);
    if (!decrypted) {
        printf("Error: Failed to allocate memory for decrypted data.\n");
        free(data);
        return;
    }
    strncpy(decrypted, message, length);

    // Encode the decrypted message into the image buffer
    int i, j, k;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            for (k = 0; k < 3; k++) {
                int index = (i * stride + j * 3 + k) * 3;
                int red = (data[index] & 0xFF) | ((decrypted[0] & 0xFF) << 8);
                int green = (data[index + 1] & 0xFF) | ((decrypted[1] & 0xFF) << 8);
                int blue = (data[index + 2] & 0xFF) | ((decrypted[2] & 0xFF) << 8);
                data[index] = red;
                data[index + 1] = green;
                data[index + 2] = blue;
            }
        }
    }

    // Write the modified image data back to the file
    FILE *outfile = fopen(image, "wb");
    if (!outfile) {
        printf("Error: Unable to open output image file.\n");
        free(data);
        free(decrypted);
        return;
    }

    fwrite(data, 1, size, outfile);
    fclose(outfile);

    printf("Successfully encoded message into image file.\n");

    free(data);
    free(decrypted);
}

void decode(char *image, char *message, int length) {
    int width, height, stride;
    unsigned char *data;

    width = height = 0;
    stride = 0;
    data = NULL;

    // Read the image file
    FILE *file = fopen(image, "rb");
    if (!file) {
        printf("Error: Unable to open image file.\n");
        return;
    }

    // Get image dimensions and create a buffer to hold the image data
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    data = (unsigned char*)malloc(size);
    if (!data) {
        printf("Error: Failed to allocate memory for image data.\n");
        fclose(file);
        return;
    }

    fread(data, 1, size, file);
    fclose(file);

    // Decode the message from the image buffer
    int i, j, k;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            for (k = 0; k < 3; k++) {
                int index = (i * stride + j * 3 + k) * 3;
                int red = data[index] & 0xFF;
                int green = data[index + 1] & 0xFF;
                int blue = data[index + 2] & 0xFF;
                int decrypted = (red << 8) | (green << 8) | (blue << 8);
                if (decrypted == 0) {
                    continue;
                }
                message[length--] = decrypted & 0xFF;
            }
        }
    }

    // Write the decrypted message to a file
    FILE *outfile = fopen("output.txt", "w");
    if (!outfile) {
        printf("Error: Unable to open output file.\n");
        free(data);
        return;
    }

    for (int i = 0; i < length; i++) {
        fprintf(outfile, "%c", message[i]);
    }

    fclose(outfile);

    printf("Successfully decoded message from image file.\n");

    free(data);
}

int main() {
    char image[] = "input.jpg";
    char message[] = "Hello, world!";
    int length = strlen(message);

    encode(image, message, length);
    decode(image, message, length);

    return 0;
}