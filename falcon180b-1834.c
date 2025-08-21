//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH];
    //initialize the image with random values
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            image[i][j] = rand()%256;
        }
    }

    //print the original image
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //flip the image horizontally
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH/2;j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-1-j];
            image[i][WIDTH-1-j] = temp;
        }
    }

    //print the flipped image
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //change the brightness of the image
    int brightness = 50;
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            image[i][j] += brightness;
            if(image[i][j]>255) {
                image[i][j] = 255;
            }
        }
    }

    //print the brightened image
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //change the contrast of the image
    float contrast = 1.5;
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            int value = (int)round(image[i][j]*contrast);
            if(value<0) {
                value = 0;
            }
            if(value>255) {
                value = 255;
            }
            image[i][j] = value;
        }
    }

    //print the contrasted image
    for(int i=0;i<HEIGHT;i++) {
        for(int j=0;j<WIDTH;j++) {
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    return 0;
}