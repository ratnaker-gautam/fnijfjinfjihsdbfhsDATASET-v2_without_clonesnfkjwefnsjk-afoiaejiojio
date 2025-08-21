//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: futuristic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_PIXELS 1000
#define MAX_ASCII_ART_WIDTH 100
#define MAX_ASCII_ART_HEIGHT 100

typedef struct{
    int width;
    int height;
    unsigned char* pixels;
}Image;

typedef struct{
    int width;
    int height;
    char* ascii_art;
}ASCIIArt;

void loadImage(Image* image, char* filename){
    FILE* fp = fopen(filename, "rb");
    if(fp == NULL){
        printf("Error loading image file.\n");
        exit(1);
    }

    fseek(fp, 18, SEEK_SET); // Skip header
    fread(&image->width, sizeof(int), 1, fp);
    fread(&image->height, sizeof(int), 1, fp);

    if(image->width > MAX_PIXELS || image->height > MAX_PIXELS){
        printf("Image dimensions too large.\n");
        exit(1);
    }

    image->pixels = malloc(image->width * image->height * sizeof(unsigned char));
    fread(image->pixels, sizeof(unsigned char), image->width * image->height, fp);

    fclose(fp);
}

void createASCIIArt(Image* image, ASCIIArt* ascii_art){
    int max_value = 0;

    for(int y = 0; y < image->height; y++){
        for(int x = 0; x < image->width; x++){
            int value = image->pixels[(y * image->width) + x];
            if(value > max_value){
                max_value = value;
            }
        }
    }

    ascii_art->width = (image->width * 8) / max_value;
    ascii_art->height = image->height * 6; // Each character is 6 lines tall

    ascii_art->ascii_art = malloc(ascii_art->width * ascii_art->height * sizeof(char));

    for(int y = 0; y < image->height; y++){
        for(int x = 0; x < image->width; x++){
            int value = image->pixels[(y * image->width) + x];

            int ascii_value = (value * ascii_art->width) / max_value;

            if(ascii_value > 0){
                int line = y * 6;
                for(int i = 0; i < 6; i++){
                    ascii_art->ascii_art[(x * 6) + line + i] = (char)('@' + ascii_value);
                }
            }
        }
    }
}

void printASCIIArt(ASCIIArt* ascii_art){
    for(int y = 0; y < ascii_art->height; y++){
        for(int x = 0; x < ascii_art->width; x++){
            printf("%c", ascii_art->ascii_art[(y * ascii_art->width) + x]);
        }
        printf("\n");
    }
}

int main(){
    Image image;
    ASCIIArt ascii_art;

    loadImage(&image, "image.bmp");
    createASCIIArt(&image, &ascii_art);
    printASCIIArt(&ascii_art);

    return 0;
}