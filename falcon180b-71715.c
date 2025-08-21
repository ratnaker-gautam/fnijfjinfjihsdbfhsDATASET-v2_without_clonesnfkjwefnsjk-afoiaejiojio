//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

#define SIZE 256

//Function to generate random watermark
void generateWatermark(int *watermark, int size) {
    srand(time(NULL));
    for(int i=0; i<size; i++) {
        watermark[i] = rand()%2;
    }
}

//Function to embed watermark in image
void embedWatermark(int *image, int *watermark, int size) {
    for(int i=0; i<size; i++) {
        image[i] = (image[i] + watermark[i])%2;
    }
}

//Function to extract watermark from image
void extractWatermark(int *image, int *watermark, int size) {
    for(int i=0; i<size; i++) {
        watermark[i] = (image[i] - watermark[i])%2;
    }
}

//Function to print binary representation of watermark
void printWatermark(int *watermark, int size) {
    for(int i=0; i<size; i++) {
        if(watermark[i] == 0) {
            printf("0");
        }
        else {
            printf("1");
        }
    }
    printf("\n");
}

int main() {
    int image[SIZE], watermark[SIZE], choice;

    //Generate random image
    for(int i=0; i<SIZE; i++) {
        image[i] = rand()%2;
    }

    //Generate random watermark
    generateWatermark(watermark, SIZE);

    //Embed watermark in image
    embedWatermark(image, watermark, SIZE);

    //Print watermarked image
    printf("Watermarked image:\n");
    for(int i=0; i<SIZE; i++) {
        printf("%d", image[i]);
    }
    printf("\n");

    //Extract watermark from image
    extractWatermark(image, watermark, SIZE);

    //Print extracted watermark
    printf("Extracted watermark:\n");
    printWatermark(watermark, SIZE);

    return 0;
}