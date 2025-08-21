//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define MAX 1000

//Function to generate watermark
void generateWatermark(int watermark[MAX][MAX]) {
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            watermark[i][j] = rand()%2;
        }
    }
}

//Function to embed watermark
void embedWatermark(int image[MAX][MAX],int watermark[MAX][MAX]) {
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            if(watermark[i][j]==1) {
                image[i][j] = image[i][j] + 10;
            }
        }
    }
}

//Function to extract watermark
void extractWatermark(int image[MAX][MAX],int watermark[MAX][MAX]) {
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            if(image[i][j] > 10) {
                watermark[i][j] = 1;
            }
            else {
                watermark[i][j] = 0;
            }
        }
    }
}

//Function to display image and watermark
void displayImage(int image[MAX][MAX]) {
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            if(image[i][j] < 10) {
                printf("  ");
            }
            else if(image[i][j] < 20) {
                printf(" *");
            }
            else {
                printf(" *");
            }
        }
        printf("\n");
    }
}

int main() {
    int image[MAX][MAX],watermark[MAX][MAX];
    int i,j;

    //Generate image
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            image[i][j] = rand()%20;
        }
    }

    //Display image
    printf("Image:\n");
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //Generate watermark
    generateWatermark(watermark);

    //Embed watermark
    embedWatermark(image,watermark);

    //Display watermarked image
    printf("\nWatermarked Image:\n");
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //Extract watermark
    extractWatermark(image,watermark);

    //Display extracted watermark
    printf("\nExtracted Watermark:\n");
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            printf("%d ",watermark[i][j]);
        }
        printf("\n");
    }

    return 0;
}