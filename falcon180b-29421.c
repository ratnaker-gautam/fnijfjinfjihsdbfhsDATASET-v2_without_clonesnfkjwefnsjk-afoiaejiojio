//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int width;
    int height;
    char *data;
} Image;

Image createImage(int width, int height) {
    Image img = {
       .width = width,
       .height = height,
       .data = malloc(width * height * 3)
    };
    
    if (!img.data) {
        printf("Error: Out of memory!\n");
        exit(1);
    }
    
    memset(img.data, 0, width * height * 3);
    
    return img;
}

void destroyImage(Image *img) {
    free(img->data);
}

void setPixel(Image *img, int x, int y, int r, int g, int b) {
    int offset = (y * img->width + x) * 3;
    
    img->data[offset] = r;
    img->data[offset + 1] = g;
    img->data[offset + 2] = b;
}

void saveImage(const char *filename, Image *img) {
    FILE *fp = fopen(filename, "wb");
    
    if (!fp) {
        printf("Error: Could not open file %s!\n", filename);
        exit(1);
    }
    
    fwrite(img->data, img->width * img->height * 3, 1, fp);
    
    fclose(fp);
}

int main() {
    Image img = createImage(500, 500);
    
    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            setPixel(&img, j, i, 255, 0, 0);
        }
    }
    
    saveImage("test.bmp", &img);
    
    destroyImage(&img);
    
    return 0;
}