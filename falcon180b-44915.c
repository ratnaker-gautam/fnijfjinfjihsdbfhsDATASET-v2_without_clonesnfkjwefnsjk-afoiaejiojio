//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 512
#define IMAGE_PATH "image.jpg"

typedef struct {
    int x, y;
} POINT;

void generate_watermark(char* watermark, char* output_path) {
    srand(time(NULL));
    int i, j;
    POINT points[200];
    for (i = 0; i < 200; i++) {
        points[i].x = rand() % SIZE;
        points[i].y = rand() % SIZE;
    }
    FILE* fp = fopen(output_path, "wb");
    fprintf(fp, "P5 %d %d 255\n", SIZE, SIZE);
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int color = 0;
            int count = 0;
            int distance = 0;
            while (count < 200) {
                distance = sqrt(pow(i - points[count].x, 2) + pow(j - points[count].y, 2));
                if (distance < 50) {
                    color = 255;
                    break;
                }
                count++;
            }
            fprintf(fp, "%d ", color);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int main() {
    char watermark[20] = "Hello, World! ";
    char output_path[50] = "watermark.bmp";
    generate_watermark(watermark, output_path);
    printf("Watermark generated successfully!\n");
    return 0;
}