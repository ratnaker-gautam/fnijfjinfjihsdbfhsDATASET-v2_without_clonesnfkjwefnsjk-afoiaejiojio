//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define W 512
#define H 512
#define N 8
#define M 8

int main() {
    int i, j, k, x, y;
    int img[H][W];
    int watermark[H][W];
    int freq[N][M];
    int w_freq[N][M];
    int sum, max_val, max_pos;

    // Read image
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Cannot open image file.\n");
        return 1;
    }
    fread(img, sizeof(int), H*W, fp);
    fclose(fp);

    // Generate watermark
    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            x = rand() % 256;
            y = rand() % 256;
            watermark[i][j] = (x + y) % 256;
        }
    }

    // Calculate DCT
    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            sum = 0;
            for (k = 0; k < N; k++) {
                for (x = 0; x < M; x++) {
                    freq[k][x] = (img[i+k][j+x] - 128) * cos(M_PI/N*k*x/M);
                }
            }
            for (k = 0; k < N; k++) {
                for (x = 0; x < M; x++) {
                    w_freq[k][x] = freq[k][x] + watermark[i][j];
                }
            }
            for (k = 0; k < N; k++) {
                for (x = 0; x < M; x++) {
                    img[i][j] += round(w_freq[k][x] * cos(M_PI/N*k*x/M));
                }
            }
        }
    }

    // Save watermarked image
    FILE *fp2 = fopen("watermark.bmp", "wb");
    if (fp2 == NULL) {
        printf("Error: Cannot create watermarked image file.\n");
        return 1;
    }
    for (i = 0; i < H; i++) {
        for (j = 0; j < W; j++) {
            fprintf(fp2, "%c", img[i][j]);
        }
    }
    fclose(fp2);

    return 0;
}