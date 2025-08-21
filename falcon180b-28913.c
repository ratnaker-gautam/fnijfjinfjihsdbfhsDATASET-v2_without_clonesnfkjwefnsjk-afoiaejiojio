//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define CHAR_SET_SIZE 96

char char_set[CHAR_SET_SIZE] = "./:;=+*#%@"
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789!\"#$%&'()*+,-./:;<=>? @[\\]^_`{|}~";

int main(int argc, char *argv[]) {
    if(argc!= 3){
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if(input_file == NULL){
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if(output_file == NULL){
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    unsigned char header[54];
    fread(header, 54, 1, input_file);

    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    if(width!= WIDTH || height!= HEIGHT){
        printf("Image dimensions do not match the expected size.\n");
        fclose(input_file);
        fclose(output_file);
        return 1;
    }

    int bytes_per_pixel = *(int *)&header[28];
    if(bytes_per_pixel!= 3){
        printf("Image must have 3 bytes per pixel (RGB).\n");
        fclose(input_file);
        fclose(output_file);
        return 1;
    }

    fprintf(output_file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    unsigned char pixel[3];
    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            fread(pixel, 3, 1, input_file);

            int r = pixel[0];
            int g = pixel[1];
            int b = pixel[2];

            int index = (r * 36 + g * 6 + b) % CHAR_SET_SIZE;
            fprintf(output_file, "%c", char_set[index]);
        }
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}