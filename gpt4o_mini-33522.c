//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel *data;
} Image;

Image* create_image(int width, int height) {
    Image *img = (Image*)malloc(sizeof(Image));
    img->width = width;
    img->height = height;
    img->data = (Pixel*)malloc(width * height * sizeof(Pixel));
    return img;
}

void free_image(Image *img) {
    if (img) {
        free(img->data);
        free(img);
    }
}

void set_pixel(Image *img, int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        img->data[y * img->width + x] = (Pixel){r, g, b};
    }
}

Pixel get_pixel(const Image *img, int x, int y) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        return img->data[y * img->width + x];
    } 
    return (Pixel){0, 0, 0}; // Return black pixel if out of bounds
}

void save_image(const char *filename, const Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        return;
    }
    
    fprintf(file, "P6\n%d %d\n255\n", img->width, img->height);
    fwrite(img->data, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

Image* load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file for reading: %s\n", filename);
        return NULL;
    }
    
    char buff[16];
    if (!fgets(buff, sizeof(buff), file)) {
        fprintf(stderr, "Error reading the file.\n");
        fclose(file);
        return NULL;
    }

    if (buff[0] != 'P' || buff[1] != '6') {
        fprintf(stderr, "Unsupported image format.\n");
        fclose(file);
        return NULL;
    }

    int width, height, max;
    fscanf(file, "%d %d %d", &width, &height, &max);
    fgetc(file); // Read the single whitespace character after max

    Image *img = create_image(width, height);
    fread(img->data, sizeof(Pixel), width * height, file);
    fclose(file);

    return img;
}

void invert_colors(Image *img) {
    for (int i = 0; i < img->width * img->height; ++i) {
        img->data[i].r = 255 - img->data[i].r;
        img->data[i].g = 255 - img->data[i].g;
        img->data[i].b = 255 - img->data[i].b;
    }
}

void print_usage() {
    printf("Image Editor Commands:\n");
    printf("1. load <filename>\n");
    printf("2. invert\n");
    printf("3. save <filename>\n");
    printf("4. exit\n");
}

int main() {
    char command[100];
    Image *img = NULL;

    printf("Welcome to the C Image Editor!\n");

    while (1) {
        print_usage();
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "load", 4) == 0) {
            char filename[95];
            sscanf(command, "load %s", filename);
            img = load_image(filename);
            if (img) {
                printf("Loaded image: %s\n", filename);
            }
        } else if (strcmp(command, "invert") == 0) {
            if (img) {
                invert_colors(img);
                printf("Inverted colors of the image.\n");
            } else {
                printf("No image loaded.\n");
            }
        } else if (strncmp(command, "save", 4) == 0) {
            char filename[95];
            sscanf(command, "save %s", filename);
            if (img) {
                save_image(filename, img);
                printf("Saved image: %s\n", filename);
            } else {
                printf("No image loaded.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command.\n");
        }
    }

    free_image(img);
    printf("Exiting the Image Editor. Goodbye!\n");
    return 0;
}