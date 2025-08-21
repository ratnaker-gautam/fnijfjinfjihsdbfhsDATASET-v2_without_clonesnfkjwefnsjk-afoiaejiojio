//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

typedef struct {
    char *data;
    int size;
} image_data;

void read_image(image_data *img, char *filename) {
    FILE *fp;
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Could not open file %s\n", filename);
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    img->size = ftell(fp);
    rewind(fp);
    img->data = malloc(img->size);
    fread(img->data, 1, img->size, fp);
    fclose(fp);
}

void write_image(image_data *img, char *filename) {
    FILE *fp;
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Could not open file %s\n", filename);
        exit(1);
    }
    fwrite(img->data, 1, img->size, fp);
    fclose(fp);
}

void hide_data(image_data *img, char *data, int datasize) {
    int i, j, k, index;
    for (i = 0, j = 0; i < img->size && j < datasize; i++) {
        if (img->data[i] == 0) {
            index = i;
            while (index < img->size && img->data[index] == 0)
                index++;
            for (k = 0; k < datasize && j < img->size; k++, j++) {
                img->data[index] = data[k];
                index++;
            }
        }
    }
}

void reveal_data(image_data *img, char *data, int datasize) {
    int i, j, k;
    for (i = 0, j = 0; i < img->size && j < datasize; i++) {
        if (img->data[i]!= 0) {
            for (k = 0; k < datasize && j < img->size; k++, j++) {
                data[k] = img->data[i];
                i++;
            }
        }
    }
}

int main() {
    image_data img1, img2;
    char *data = "This is a secret message.";
    int datasize = strlen(data);

    read_image(&img1, "image1.jpg");
    hide_data(&img1, data, datasize);
    write_image(&img1, "image1_stego.jpg");

    read_image(&img2, "image2.jpg");
    reveal_data(&img2, data, datasize);
    write_image(&img2, "image2_stego.jpg");

    return 0;
}