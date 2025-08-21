//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Read an image from a file
unsigned char* readImage(char* filename, int* width, int* height) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, sizeof(unsigned char), 54, fp) != 54) {
        perror("Error reading header");
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file is not a valid BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Get the image width and height
    *width = *(int*)&header[18];
    *height = *(int*)&header[22];

    // Allocate memory for the image data
    unsigned char* data = (unsigned char*)malloc(*width * *height * 3);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, sizeof(unsigned char), *width * *height * 3, fp) != *width * *height * 3) {
        perror("Error reading image data");
        fclose(fp);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(fp);

    return data;
}

// Write an image to a file
void writeImage(char* filename, unsigned char* data, int width, int height) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the header
    unsigned char header[54];
    header[0] = 'B';
    header[1] = 'M';
    *(int*)&header[2] = 54 + width * height * 3;
    *(int*)&header[10] = 54;
    *(int*)&header[14] = 40;
    *(int*)&header[18] = width;
    *(int*)&header[22] = height;
    *(short*)&header[26] = 1;
    *(short*)&header[28] = 24;
    *(int*)&header[30] = 0;
    *(int*)&header[34] = width * height * 3;
    *(int*)&header[38] = 0;
    *(int*)&header[42] = 0;
    *(int*)&header[46] = 0;
    *(int*)&header[50] = 0;
    if (fwrite(header, sizeof(unsigned char), 54, fp) != 54) {
        perror("Error writing header");
        fclose(fp);
        return;
    }

    // Write the image data
    if (fwrite(data, sizeof(unsigned char), width * height * 3, fp) != width * height * 3) {
        perror("Error writing image data");
        fclose(fp);
        return;
    }

    // Close the file
    fclose(fp);
}

// Embed a watermark in an image
void embedWatermark(unsigned char* data, int width, int height, char* watermark) {
    // Convert the watermark to a binary string
    int watermarkLength = strlen(watermark);
    char* watermarkBinary = (char*)malloc(watermarkLength * 8 + 1);
    for (int i = 0; i < watermarkLength; i++) {
        for (int j = 0; j < 8; j++) {
            watermarkBinary[i * 8 + j] = (watermark[i] >> j) & 1 ? '1' : '0';
        }
    }
    watermarkBinary[watermarkLength * 8] = '\0';

    // Embed the watermark in the image data
    int watermarkIndex = 0;
    for (int i = 0; i < width * height * 3; i++) {
        if (watermarkIndex < watermarkLength * 8) {
            int bit = watermarkBinary[watermarkIndex] - '0';
            data[i] = (data[i] & 0xFE) | bit;
            watermarkIndex++;
        }
    }

    free(watermarkBinary);
}

// Extract a watermark from an image
char* extractWatermark(unsigned char* data, int width, int height) {
    // Extract the watermark from the image data
    int watermarkLength = width * height * 3 / 8;
    char* watermark = (char*)malloc(watermarkLength + 1);
    for (int i = 0; i < watermarkLength; i++) {
        int bit = data[i * 8] & 1;
        for (int j = 1; j < 8; j++) {
            bit |= (data[i * 8 + j] & 1) << j;
        }
        watermark[i] = (char)bit;
    }
    watermark[watermarkLength] = '\0';

    return watermark;
}

int main() {
    // Read the original image
    int width, height;
    unsigned char* data = readImage("original.bmp", &width, &height);
    if (data == NULL) {
        return 1;
    }

    // Embed the watermark in the image
    embedWatermark(data, width, height, "This is a watermark!");

    // Write the watermarked image to a file
    writeImage("watermarked.bmp", data, width, height);

    // Free the memory allocated for the image data
    free(data);

    // Read the watermarked image
    data = readImage("watermarked.bmp", &width, &height);
    if (data == NULL) {
        return 1;
    }

    // Extract the watermark from the image
    char* watermark = extractWatermark(data, width, height);

    // Free the memory allocated for the image data
    free(data);

    // Print the extracted watermark
    printf("Extracted watermark: %s\n", watermark);

    // Free the memory allocated for the watermark
    free(watermark);

    return 0;
}