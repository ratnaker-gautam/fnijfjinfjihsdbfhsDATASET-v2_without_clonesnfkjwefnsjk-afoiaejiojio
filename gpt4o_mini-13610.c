//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define ASCII_CHARS "@%#*+=-:. "
#define ASCII_SIZE (sizeof(ASCII_CHARS) - 1)
#define WIDTH 80
#define HEIGHT 40

void print_legend() {
    printf("\nWelcome to the ASCII Art Converter 3000!\n");
    printf("Where pixels become poetry and bytes become bytes of laughter!\n");
    printf("Here's the deal: convert pictures into those fancy ASCII characters.\n");
    printf("You bring the picture, we'll provide the laughter (and ASCII)!\n\n");
}

char get_ascii_char(int gray_level) {
    return ASCII_CHARS[(gray_level * ASCII_SIZE) / 256];
}

void convert_image_to_ascii(const unsigned char *image, char *ascii_art, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = y * width + x;
            int gray_level = (image[index * 3] + image[index * 3 + 1] + image[index * 3 + 2]) / 3;
            ascii_art[index] = get_ascii_char(gray_level);
        }
    }
}

void print_ascii_art(const char *ascii_art, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            putchar(ascii_art[y * width + x]);
        }
        putchar('\n');
    }
}

unsigned char* load_image(const char* filename, int *width, int *height) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Oh no! Couldn't open the file '%s'! Maybe it's too shy?\n", filename);
        exit(1);
    }
    
    // Pseudo code for loading image...
    *width = WIDTH;    // Just some made-up values for our demo!
    *height = HEIGHT;  // This is like a mini Picasso to keep us going!

    unsigned char *image = (unsigned char*)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Oops! Out of memory. Call the memory doctors!\n");
        fclose(f);
        exit(1);
    }

    for (int i = 0; i < WIDTH * HEIGHT * 3; i++) {
        image[i] = rand() % 256;  // Random data to cheer up our ASCII!
    }
    
    fclose(f);
    return image;
}

void cleanup(unsigned char *image) {
    free(image);
    printf("Bye! Remember to recycle your creativity!\n");
}

int main(int argc, char *argv[]) {
    print_legend();

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    int width, height;
    unsigned char *image = load_image(argv[1], &width, &height);

    char *ascii_art = (char*)malloc(width * height);
    if (!ascii_art) {
        fprintf(stderr, "Oh dear! Not enough space for ASCII thoughts!\n");
        cleanup(image);
        return 1;
    }

    convert_image_to_ascii(image, ascii_art, width, height);
    
    printf("\nHere comes your ASCII masterpiece!\n");
    print_ascii_art(ascii_art, width, height);
    
    cleanup(image);
    free(ascii_art);
    
    return 0;
}