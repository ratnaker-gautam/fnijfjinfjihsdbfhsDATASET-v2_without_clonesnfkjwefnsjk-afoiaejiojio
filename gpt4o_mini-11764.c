//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    int max_value;
    unsigned char *data;
} Image;

Image *read_pgm(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return NULL;
    }

    char format[3];
    fgets(format, sizeof(format), file);
    if (strcmp(format, "P5\n") != 0) {
        fprintf(stderr, "Unsupported PGM format\n");
        fclose(file);
        return NULL;
    }

    Image *img = (Image *)malloc(sizeof(Image));
    fscanf(file, "%d %d %d\n", &img->width, &img->height, &img->max_value);

    img->data = (unsigned char *)malloc(img->width * img->height);
    fread(img->data, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
    return img;
}

void write_pgm(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to open file");
        return;
    }
    
    fprintf(file, "P5\n%d %d\n%d\n", img->width, img->height, img->max_value);
    fwrite(img->data, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void embed_watermark(Image *img, const char *watermark, int wm_width, int wm_height) {
    for (int i = 0; i < wm_height; i++) {
        for (int j = 0; j < wm_width; j++) {
            int img_index = (i * img->width + j);
            if (i < img->height && j < img->width && watermark[i * wm_width + j] > 0) {
                // Apply watermark by modifying pixel intensity
                img->data[img_index] = img->data[img_index] > 250 ? img->data[img_index] - 5 : img->data[img_index];
            }
        }
    }
}

void display_image(Image *img) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            printf("%3d ", img->data[i * img->width + j]);
        }
        printf("\n");
    }
}

void free_image(Image *img) {
    if (img) {
        free(img->data);
        free(img);
    }
}

int main() {
    const char *input_filename = "input.pgm";
    const char *output_filename = "watermarked_output.pgm";

    Image *img = read_pgm(input_filename);
    if (!img) {
        return EXIT_FAILURE;
    }

    // Simple binary watermark
    const char watermark[] = {
        1, 1, 1, 1, 1,
        1, 0, 0, 0, 1,
        1, 0, 1, 0, 1,
        1, 0, 0, 0, 1,
        1, 1, 1, 1, 1
    };

    embed_watermark(img, watermark, 5, 5);
    
    write_pgm(output_filename, img);
    printf("Watermark has been embedded into the image. Output saved to %s\n", output_filename);
    
    // Uncomment to display the watermarked image in the terminal
    // display_image(img);

    free_image(img);
    return EXIT_SUCCESS;
}