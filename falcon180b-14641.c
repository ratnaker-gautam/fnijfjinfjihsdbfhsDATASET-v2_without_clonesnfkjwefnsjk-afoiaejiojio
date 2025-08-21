//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define IMAGE_SIZE 512 // size of the image
#define DATA_SIZE 1024 // size of the data to be hidden
#define WIDTH 8 // width of the image
#define HEIGHT 8 // height of the image

typedef struct {
    int red;
    int green;
    int blue;
} pixel;

void initialize_image(pixel* image) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i].red = 0;
        image[i].green = 0;
        image[i].blue = 0;
    }
}

void print_image(pixel* image) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        printf("%d ", image[i].red);
    }
    printf("\n");
}

void hide_data(pixel* image, char* data, int data_size) {
    int index = 0;
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % 3 == 0) { // hide data in every third pixel
            image[i].red = (int)data[index] - '0';
            index++;
        }
    }
}

void extract_data(pixel* image, char* data, int data_size) {
    int index = 0;
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % 3 == 0) { // extract data from every third pixel
            data[index] = (char)(image[i].red + '0');
            index++;
        }
    }
}

int main() {
    pixel image[IMAGE_SIZE];
    initialize_image(image);

    // hide data in the image
    char data[DATA_SIZE] = "This is some hidden data.";
    hide_data(image, data, strlen(data));

    // print the image with hidden data
    printf("Image with hidden data:\n");
    print_image(image);

    // extract the hidden data from the image
    char extracted_data[DATA_SIZE];
    extract_data(image, extracted_data, strlen(data));

    // print the extracted data
    printf("\nExtracted data:\n%s\n", extracted_data);

    return 0;
}