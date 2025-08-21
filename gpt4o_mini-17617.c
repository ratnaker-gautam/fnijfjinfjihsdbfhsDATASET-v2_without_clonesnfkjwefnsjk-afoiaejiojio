//GPT-4o-mini DATASET v1.0 Category: Image Steganography ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PIXELS 10000

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    char format[3];
    int width;
    int height;
    Pixel pixels[MAX_PIXELS];
} Image;

void read_ppm(const char *filename, Image *image) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    fgets(image->format, sizeof(image->format), file);
    fscanf(file, "%d %d", &image->width, &image->height);
    int maxval;
    fscanf(file, "%d", &maxval);
    for (int i = 0; i < image->width * image->height; i++) {
        fread(&image->pixels[i].r, sizeof(unsigned char), 1, file);
        fread(&image->pixels[i].g, sizeof(unsigned char), 1, file);
        fread(&image->pixels[i].b, sizeof(unsigned char), 1, file);
    }

    fclose(file);
}

void write_ppm(const char *filename, Image *image) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }

    fprintf(file, "%s\n%d %d\n255\n", image->format, image->width, image->height);
    for (int i = 0; i < image->width * image->height; i++) {
        fwrite(&image->pixels[i].r, sizeof(unsigned char), 1, file);
        fwrite(&image->pixels[i].g, sizeof(unsigned char), 1, file);
        fwrite(&image->pixels[i].b, sizeof(unsigned char), 1, file);
    }

    fclose(file);
}

void embed_message(Image *image, const char *message) {
    int message_length = strlen(message);
    int i;

    for (i = 0; i < message_length && i < image->width * image->height; i++) {
        image->pixels[i].r = (image->pixels[i].r & ~1) | (message[i] & 1);
    }

    // Indicate end of message with a special character (ASCII value 0)
    if (i < image->width * image->height) {
        image->pixels[i].r = (image->pixels[i].r & ~1);
    }
}

void extract_message(Image *image, char *message, int max_length) {
    int i;
    for (i = 0; i < max_length && i < image->width * image->height; i++) {
        message[i] = (image->pixels[i].r & 1);
        if (message[i] == 0) {
            break;
        }
    }
    message[i] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <embed/extract> <input_image.ppm> <output_image.ppm/message>\n", argv[0]);
        return 1;
    }

    Image image;
    read_ppm(argv[2], &image);

    if (strcmp(argv[1], "embed") == 0) {
        const char *secret_message = argv[3];
        embed_message(&image, secret_message);
        write_ppm(argv[2], &image);
        printf("Message embedded successfully!\n");
    } else if (strcmp(argv[1], "extract") == 0) {
        char message[100];
        extract_message(&image, message, sizeof(message));
        printf("Extracted message: %s\n", message);
    } else {
        printf("Invalid operation! Use 'embed' or 'extract'.\n");
        return 1;
    }

    return 0;
}