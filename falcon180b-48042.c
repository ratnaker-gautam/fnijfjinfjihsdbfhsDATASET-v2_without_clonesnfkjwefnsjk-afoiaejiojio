//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: minimalist
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include<ctype.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define MAX_CHARS (MAX_WIDTH*MAX_HEIGHT)

// Function to convert image to ASCII art
void image_to_ascii(char *filename, char *output) {
    FILE *fp;
    int width, height, channels;
    unsigned char *data;
    double max_value;
    int i, j, k, x, y, c;

    // Open image file
    fp = fopen(filename, "rb");
    if(fp == NULL) {
        printf("Error opening image file.\n");
        exit(1);
    }

    // Read image properties
    fseek(fp, 18, SEEK_SET);
    fread(&width, 4, 1, fp);
    fread(&height, 4, 1, fp);
    fread(&channels, 4, 1, fp);

    // Allocate memory for image data
    data = (unsigned char *)malloc(width*height*channels);
    if(data == NULL) {
        printf("Error allocating memory for image data.\n");
        exit(1);
    }

    // Read image data
    fseek(fp, 54, SEEK_SET);
    fread(data, 1, width*height*channels, fp);

    // Convert image data to ASCII art
    max_value = pow(256.0, channels-1);
    for(i=0; i<height; i++) {
        for(j=0; j<width; j++) {
            x = j*height + i;
            c = 32;
            for(k=0; k<channels; k++) {
                y = data[x*channels + k]*max_value;
                if(y > c*max_value/256.0) {
                    c = (int)(y*256.0/max_value) + 32;
                }
            }
            output[x*MAX_HEIGHT + i] = c;
        }
    }

    // Save ASCII art to file
    FILE *outfp;
    outfp = fopen(output, "w");
    if(outfp == NULL) {
        printf("Error creating output file.\n");
        exit(1);
    }
    fwrite(output, 1, MAX_CHARS, outfp);
    fclose(outfp);

    // Free memory
    free(data);
    fclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
    if(argc!= 3) {
        printf("Usage: %s <input_image> <output_ascii_art>\n", argv[0]);
        exit(1);
    }
    image_to_ascii(argv[1], argv[2]);
    return 0;
}