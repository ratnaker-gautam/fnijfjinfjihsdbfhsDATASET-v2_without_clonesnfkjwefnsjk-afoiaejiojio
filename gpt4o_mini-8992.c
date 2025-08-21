//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 40

typedef struct {
    char pixels[HEIGHT][WIDTH];
} Image;

void initialize_image(Image *img) {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            img->pixels[y][x] = '.';
        }
    }
}

void draw_rectangle(Image *img, int x, int y, int width, int height, char ch) {
    for(int j = 0; j < height; j++) {
        for(int i = 0; i < width; i++) {
            if (y + j < HEIGHT && x + i < WIDTH) {
                img->pixels[y + j][x + i] = ch;
            }
        }
    }
}

void display_image(const Image *img) {
    system("clear"); // Clear terminal for better display
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            putchar(img->pixels[y][x]);
        }
        putchar('\n');
    }
}

void apply_grayscale(Image *img) {
    // In a simple text-based editor, we can represent "grayscale" as a shading based on pixel position.
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if(img->pixels[y][x] == '#') {
                img->pixels[y][x] = '+';
            }
        }
    }
}

void save_image(const Image *img, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }
    for(int y = 0; y < HEIGHT; y++) {
        fwrite(img->pixels[y], sizeof(char), WIDTH, file);
        fputc('\n', file);
    }
    fclose(file);
}

void load_image(Image *img, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    for(int y = 0; y < HEIGHT; y++) {
        fread(img->pixels[y], sizeof(char), WIDTH, file);
        img->pixels[y][WIDTH - 1] = '\0'; // Ensure null termination for safety
        if (y < HEIGHT - 1) fgetc(file); // Read the newline character
    }
    fclose(file);
}

int main() {
    Image img;
    initialize_image(&img);
    
    int choice, x, y, width, height;
    char ch;
    char filename[50];

    while(1) {
        printf("Simple C Image Editor\n");
        printf("1. Draw Rectangle\n");
        printf("2. Apply Grayscale\n");
        printf("3. Display Image\n");
        printf("4. Save Image\n");
        printf("5. Load Image\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter x, y, width, height, character: ");
                scanf("%d %d %d %d %c", &x, &y, &width, &height, &ch);
                draw_rectangle(&img, x, y, width, height, ch);
                break;
            case 2:
                apply_grayscale(&img);
                break;
            case 3:
                display_image(&img);
                break;
            case 4:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                save_image(&img, filename);
                break;
            case 5:
                printf("Enter filename to load: ");
                scanf("%s", filename);
                load_image(&img, filename);
                break;
            case 0:
                exit(0);
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}