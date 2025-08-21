//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// A canvas for our poetic masterpiece
typedef struct Canvas {
    char** lines;
    size_t width;
    size_t height;
} Canvas;

// Initialize a new, empty canvas
Canvas* new_canvas(size_t width, size_t height) {
    Canvas* canvas = calloc(1, sizeof(Canvas));
    if (!canvas) {
        fprintf(stderr, "Failed to allocate memory for canvas.\n");
        exit(EXIT_FAILURE);
    }

    canvas->width = width;
    canvas->height = height;
    canvas->lines = calloc(height, sizeof(char*));
    if (!canvas->lines) {
        free(canvas);
        fprintf(stderr, "Failed to allocate memory for lines.\n");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < height; ++i) {
        canvas->lines[i] = calloc(width, sizeof(char));
        if (!canvas->lines[i]) {
            for (size_t j = 0; j < i; ++j) {
                free(canvas->lines[j]);
            }
            free(canvas->lines);
            free(canvas);
            fprintf(stderr, "Failed to allocate memory for line %zu.\n", i);
            exit(EXIT_FAILURE);
        }
    }

    return canvas;
}

// Fill a canvas with random, poetic words
void fill_canvas(Canvas* canvas) {
    const char* words[] = {
        "moonbeams",
        "whispers",
        "dreams",
        "butterflies",
        "rainbows",
        "serenity",
        "love",
        "passion",
        "inspiration",
        "hope"
    };

    for (size_t i = 0; i < canvas->height; ++i) {
        for (size_t j = 0; j < canvas->width; ++j) {
            int random_index = rand() % (sizeof(words) / sizeof(char*));
            canvas->lines[i][j] = words[random_index][(j + rand() % 10) % strlen(words[random_index])];
        }
        canvas->lines[i][canvas->width] = '\0';
    }
}

// Display the contents of a canvas
void display_canvas(const Canvas* canvas) {
    for (size_t i = 0; i < canvas->height; ++i) {
        printf("%s\n", canvas->lines[i]);
    }
}

// Free the memory allocated for a canvas
void free_canvas(Canvas* canvas) {
    for (size_t i = 0; i < canvas->height; ++i) {
        free(canvas->lines[i]);
    }
    free(canvas->lines);
    free(canvas);
}

int main() {
    srand(time(NULL));

    Canvas* canvas = new_canvas(30, 10);
    fill_canvas(canvas);
    display_canvas(canvas);

    free_canvas(canvas);

    return EXIT_SUCCESS;
}