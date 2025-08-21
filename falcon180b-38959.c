//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000
#define MAX_CHARS 1000000

typedef struct {
    char *text;
    int font_size;
    int color;
} TextLayer;

typedef struct {
    int width;
    int height;
    int num_layers;
    TextLayer layers[MAX_HEIGHT];
} Image;

void init_image(Image *img, int width, int height) {
    img->width = width;
    img->height = height;
    img->num_layers = 0;
}

void add_text_layer(Image *img, const char *text, int font_size, int color) {
    if (img->num_layers >= MAX_HEIGHT) {
        printf("Error: Too many layers\n");
        return;
    }

    TextLayer layer;
    layer.text = strdup(text);
    layer.font_size = font_size;
    layer.color = color;

    img->layers[img->num_layers++] = layer;
}

void draw_image(Image *img) {
    for (int i = 0; i < img->num_layers; i++) {
        TextLayer layer = img->layers[i];
        int x = (MAX_WIDTH - strlen(layer.text) * layer.font_size) / 2;
        int y = i * (MAX_HEIGHT / img->num_layers);

        for (int j = 0; j < strlen(layer.text); j++) {
            char ch = layer.text[j];
            if (isalpha(ch)) {
                printf("%c", ch);
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    Image img;
    init_image(&img, 80, 25);

    add_text_layer(&img, "Hello, world!", 24, 0x0000FF);
    add_text_layer(&img, "How are you?", 18, 0x00FF00);

    draw_image(&img);

    return 0;
}