//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: happy
// Let's add some sparkle to your image processing adventures!

#include <stdio.h>
#include <stdlib.h>

// Define the image dimensions for our pixel playground
#define WIDTH 512
#define HEIGHT 512

// Let's create our pixel party members: red, green, blue, and alpha!
typedef struct Pixel {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Pixel;

// Prepare our canvas for painting!
Pixel image[WIDTH][HEIGHT];

// Main function: the heart of our image processing journey
int main() {
    printf(" Welcome to our Image Processing Playground! Let's start the fun! \n");

    // Time to open the gates and let the pixels in!
    printf(" Opening the image door... \n");
    FILE *fp = fopen("image.raw", "rb");
    if (fp == NULL) {
        printf(" Oops! Couldn't find your image. Check the path! \n");
        return 1;
    }

    // Let's read every pixel and give it a place on our canvas!
    printf(" Filling the canvas with pixels... \n");
    fread(image, sizeof(Pixel), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Choose your adventure: flip the image like a pancake or adjust the brightness/contrast!

    // Flip the image upside down? Why not!
    printf(" Feeling upside down? Let's flip the image! \n");
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Swap the pixel pals at the top and bottom!
            Pixel temp = image[i][j];
            image[i][j] = image[HEIGHT - 1 - i][j];
            image[HEIGHT - 1 - i][j] = temp;
        }
    }

    // Adjust the brightness and contrast? Let's make it sparkle!
    printf(" Let's add some extra sparkle with brightness and contrast! \n");
    float brightness, contrast;
    printf(" How much brighter do you want it? (0-255): ");
    scanf("%f", &brightness);
    printf(" And how about the contrast? (0-1): ");
    scanf("%f", &contrast);

    // Brightness adjustments: give each pixel a boost!
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j].r += brightness;
            image[i][j].g += brightness;
            image[i][j].b += brightness;
        }
    }

    // Contrast adjustments: let's emphasize the differences!
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j].r = (image[i][j].r - 128) * contrast + 128;
            image[i][j].g = (image[i][j].g - 128) * contrast + 128;
            image[i][j].b = (image[i][j].b - 128) * contrast + 128;
        }
    }

    // Time to save our masterpiece!
    printf(" Saving your magical image... \n");
    FILE *fp_out = fopen("processed_image.raw", "wb");
    fwrite(image, sizeof(Pixel), WIDTH * HEIGHT, fp_out);
    fclose(fp_out);

    printf(" Your image is ready to dazzle the world! Check it out! \n");
    return 0;
}