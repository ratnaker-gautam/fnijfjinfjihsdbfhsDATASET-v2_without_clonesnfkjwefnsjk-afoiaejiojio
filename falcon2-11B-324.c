//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    FILE *file = fopen("image.ppm", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    
    char c;
    int width, height;
    fscanf(file, "%d %d %c\n", &width, &height, &c);
    fclose(file);
    
    int pixels[width * height];
    
    file = fopen("image.ppm", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    
    int i, j;
    for (i = 0; i < width * height; i++) {
        fscanf(file, "%d\n", &pixels[i]);
    }
    fclose(file);
    
    int r, g, b;
    int color[3];
    
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            r = pixels[i * width + j];
            g = pixels[(i * width) + (j * 3) + 1];
            b = pixels[(i * width) + (j * 3) + 2];
            color[0] = r;
            color[1] = g;
            color[2] = b;
            drawPixel(j, i, color);
        }
    }
    
    return 0;
}

void drawPixel(int x, int y, int color[3]) {
    int r, g, b;
    
    r = color[0];
    g = color[1];
    b = color[2];
    
    printf("%d %d %d\n", r, g, b);
}