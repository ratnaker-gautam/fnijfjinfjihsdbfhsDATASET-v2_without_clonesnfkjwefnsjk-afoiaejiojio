//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

int main() {

    int image[HEIGHT][WIDTH]; //initialize the image with zeros
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            image[i][j]=0;
        }
    }

    //draw a circle in the center of the image
    int x=50;
    int y=50;
    for(int i=0;i<50;i++){
        for(int j=0;j<50;j++){
            if(i*i+j*j<=25*25){
                image[y+i][x+j]=MAX_VALUE;
            }
        }
    }

    //display the original image
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //flip the image horizontally
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            image[i][j]=image[i][WIDTH-1-j];
        }
    }

    //display the flipped image
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //change the brightness of the image
    int brightness=130;
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            image[i][j]=(image[i][j]*brightness)/MAX_VALUE;
        }
    }

    //display the brightened image
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    //change the contrast of the image
    int contrast=150;
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            image[i][j]=(image[i][j]*contrast)/MAX_VALUE;
        }
    }

    //display the contrasted image
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            printf("%d ",image[i][j]);
        }
        printf("\n");
    }

    return 0;
}