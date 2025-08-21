//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to load image from file
int load_image(char *filename, unsigned char **image, int *width, int *height) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }
    
    *image = (unsigned char*)malloc(*width * *height);
    if (*image == NULL) {
        printf("Error allocating memory\n");
        fclose(file);
        return 1;
    }
    
    *width = fread(*image, sizeof(unsigned char), *width * *height, file);
    if (*width!= *width * *height) {
        printf("Error reading image\n");
        free(*image);
        fclose(file);
        return 1;
    }
    
    fclose(file);
    
    return 0;
}

// Function to save image to file
int save_image(char *filename, unsigned char *image, int width, int height) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }
    
    fwrite(image, sizeof(unsigned char), width * height, file);
    fclose(file);
    
    return 0;
}

// Function to display image
void display_image(unsigned char *image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%c", (char)image[y * width + x]);
        }
        printf("\n");
    }
}

int main() {
    char filename[256];
    printf("Enter image filename: ");
    fgets(filename, sizeof(filename), stdin);
    
    // Load image
    unsigned char *image = NULL;
    int width = 0;
    int height = 0;
    if (load_image(filename, &image, &width, &height)!= 0) {
        return 1;
    }
    
    // Display image
    printf("Image loaded successfully\n");
    display_image(image, width, height);
    
    // Save image
    printf("Enter output filename: ");
    fgets(filename, sizeof(filename), stdin);
    if (save_image(filename, image, width, height)!= 0) {
        printf("Error saving image\n");
    } else {
        printf("Image saved successfully\n");
    }
    
    free(image);
    
    return 0;
}