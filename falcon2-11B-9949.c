//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

// Define the size of the image
#define WIDTH 640
#define HEIGHT 480

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage: %s <input_image> <output_image>\n", argv[0]);
        return 1;
    }

    // Open the input image
    FILE *inFile = fopen(argv[1], "rb");
    if (inFile == NULL)
    {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    // Open the output image
    FILE *outFile = fopen(argv[2], "wb");
    if (outFile == NULL)
    {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(inFile);
        return 1;
    }

    // Read the input image
    unsigned char *imageData = (unsigned char*)malloc(WIDTH * HEIGHT * sizeof(unsigned char));
    if (imageData == NULL)
    {
        printf("Error allocating memory for image data\n");
        fclose(inFile);
        fclose(outFile);
        return 1;
    }
    if (fread(imageData, 1, WIDTH * HEIGHT * sizeof(unsigned char), inFile)!= WIDTH * HEIGHT * sizeof(unsigned char))
    {
        printf("Error reading input image\n");
        free(imageData);
        fclose(inFile);
        fclose(outFile);
        return 1;
    }

    // Generate a random secret message
    char secretMessage[100];
    srand(time(NULL));
    for (int i = 0; i < 100; i++)
    {
        secretMessage[i] = 'a' + rand() % 26;
    }

    // Hide the message in the LSB of each pixel
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            unsigned char red = imageData[y * WIDTH + x];
            unsigned char green = imageData[(y * WIDTH) + 1 + x];
            unsigned char blue = imageData[(y * WIDTH) + 2 + x];
            unsigned char alpha = imageData[(y * WIDTH) + 3 + x];

            // Extract the LSB of each color component
            unsigned char redLSB = (red & 0x01) << 7;
            unsigned char greenLSB = (green & 0x01) << 5;
            unsigned char blueLSB = (blue & 0x01) << 3;
            unsigned char alphaLSB = (alpha & 0x01) << 1;

            // Hide the secret message in the LSB of each color component
            redLSB += secretMessage[x % 100];
            greenLSB += secretMessage[y % 100];
            blueLSB += secretMessage[x % 100];
            alphaLSB += secretMessage[y % 100];

            // Combine the modified LSB with the original color component
            red &= ~(0x01 << 7);
            green &= ~(0x01 << 5);
            blue &= ~(0x01 << 3);
            alpha &= ~(0x01 << 1);
            red |= redLSB;
            green |= greenLSB;
            blue |= blueLSB;
            alpha |= alphaLSB;

            // Write the modified color components back to the image data
            imageData[y * WIDTH + x] = red;
            imageData[(y * WIDTH) + 1 + x] = green;
            imageData[(y * WIDTH) + 2 + x] = blue;
            imageData[(y * WIDTH) + 3 + x] = alpha;
        }
    }

    // Write the modified image data to the output file
    if (fwrite(imageData, 1, WIDTH * HEIGHT * sizeof(unsigned char), outFile)!= WIDTH * HEIGHT * sizeof(unsigned char))
    {
        printf("Error writing output image\n");
        fclose(inFile);
        fclose(outFile);
        free(imageData);
        return 1;
    }

    // Clean up
    fclose(inFile);
    fclose(outFile);
    free(imageData);

    return 0;
}