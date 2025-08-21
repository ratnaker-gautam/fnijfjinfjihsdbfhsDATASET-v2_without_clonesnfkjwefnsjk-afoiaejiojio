//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 8 //size of image
#define M 4 //size of watermark

int main() {

    int image[N][N], watermark[M][M], watermarked_image[N][N];
    int i, j, k, l, index;

    //initialize image
    for(i=0; i<N; i++)
        for(j=0; j<N; j++)
            image[i][j] = rand()%256;

    //initialize watermark
    for(i=0; i<M; i++)
        for(j=0; j<M; j++) {
            if(i==0 || i==M-1 || j==0 || j==M-1)
                watermark[i][j] = 255;
            else
                watermark[i][j] = 0;
        }

    //embed watermark
    for(i=0; i<N; i++) {
        for(j=0; j<N; j++) {
            index = 0;
            for(k=0; k<M; k++) {
                for(l=0; l<M; l++) {
                    if(i+k<N && j+l<N) {
                        watermarked_image[i+k][j+l] = (image[i][j]*(M-1-index) + watermark[k][l]*(index+1))/(M-1);
                        index++;
                    }
                }
            }
        }
    }

    //display image and watermarked image
    for(i=0; i<N; i++) {
        for(j=0; j<N; j++) {
            printf("%d ", watermarked_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}