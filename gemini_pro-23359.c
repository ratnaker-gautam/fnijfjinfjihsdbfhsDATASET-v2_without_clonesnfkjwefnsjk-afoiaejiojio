//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGE_SIZE 1024
#define MAX_LINE_LENGTH 1024

typedef struct {
    int width;
    int height;
    char data[MAX_IMAGE_SIZE][MAX_LINE_LENGTH];
} Image;

Image *read_image(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for image\n");
        fclose(file);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        if (line_num == 0) {
            sscanf(line, "%d %d", &image->width, &image->height);
        } else {
            strcpy(image->data[line_num - 1], line);
        }
        line_num++;
    }

    fclose(file);

    return image;
}

void write_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }

    fprintf(file, "%d %d\n", image->width, image->height);
    for (int i = 0; i < image->height; i++) {
        fprintf(file, "%s", image->data[i]);
    }

    fclose(file);
}

void flip_image_horizontal(Image *image) {
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width / 2; j++) {
            char temp = image->data[i][j];
            image->data[i][j] = image->data[i][image->width - j - 1];
            image->data[i][image->width - j - 1] = temp;
        }
    }
}

void flip_image_vertical(Image *image) {
    for (int i = 0; i < image->height / 2; i++) {
        for (int j = 0; j < image->width; j++) {
            char temp = image->data[i][j];
            image->data[i][j] = image->data[image->height - i - 1][j];
            image->data[image->height - i - 1][j] = temp;
        }
    }
}

void rotate_image_clockwise(Image *image) {
    Image *new_image = malloc(sizeof(Image));
    if (new_image == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for new image\n");
        return;
    }

    new_image->width = image->height;
    new_image->height = image->width;

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            new_image->data[j][new_image->height - i - 1] = image->data[i][j];
        }
    }

    free(image);
    *image = *new_image;
    free(new_image);
}

void rotate_image_counterclockwise(Image *image) {
    Image *new_image = malloc(sizeof(Image));
    if (new_image == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for new image\n");
        return;
    }

    new_image->width = image->height;
    new_image->height = image->width;

    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            new_image->data[new_image->width - j - 1][i] = image->data[i][j];
        }
    }

    free(image);
    *image = *new_image;
    free(new_image);
}

void print_usage() {
    printf("Usage: image_editor <input_image> <output_image> <operation>\n");
    printf("Operations:\n");
    printf("  -h: Flip image horizontally\n");
    printf("  -v: Flip image vertically\n");
    printf("  -c: Rotate image clockwise\n");
    printf("  -cc: Rotate image counterclockwise\n");
}

int main(int argc, char **argv) {
    if (argc != 4) {
        print_usage();
        return 1;
    }

    char *input_image = argv[1];
    char *output_image = argv[2];
    char *operation = argv[3];

    Image *image = read_image(input_image);
    if (image == NULL) {
        return 1;
    }

    if (strcmp(operation, "-h") == 0) {
        flip_image_horizontal(image);
    } else if (strcmp(operation, "-v") == 0) {
        flip_image_vertical(image);
    } else if (strcmp(operation, "-c") == 0) {
        rotate_image_clockwise(image);
    } else if (strcmp(operation, "-cc") == 0) {
        rotate_image_counterclockwise(image);
    } else {
        print_usage();
        free(image);
        return 1;
    }

    write_image(image, output_image);
    free(image);

    return 0;
}