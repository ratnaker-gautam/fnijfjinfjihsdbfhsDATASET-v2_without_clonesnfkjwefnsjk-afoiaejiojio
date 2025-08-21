//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: funny
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char uchar;
typedef struct {
    int width;
    int height;
    uchar *data;
} Image;

Image* load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Oops! I can't find the image! Did you hide it? 🤔\n");
        return NULL;
    }
    
    // Skip the header (assuming a simple PPM format for demonstration)
    fseek(file, 15, SEEK_SET);
    
    Image *img = malloc(sizeof(Image));
    if (!img) {
        printf("Memory can't escape, it’s stuck! 🤦‍♂️\n");
        fclose(file);
        return NULL;
    }

    fread(&img->width, sizeof(int), 1, file);
    fread(&img->height, sizeof(int), 1, file);
    img->data = malloc(img->width * img->height * 3);
    fread(img->data, 3, img->width * img->height, file);
    
    fclose(file);
    printf("Ding, ding, ding! Loaded the image successfully! 📸\n");
    return img;
}

void flip_image(Image *img) {
    printf("Hold on tight, it's flip time! 🔄\n");
    uchar *flipped_data = malloc(img->width * img->height * 3);
    
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            int src_index = (y * img->width + x) * 3;
            int dest_index = (y * img->width + (img->width - x - 1)) * 3;
            flipped_data[dest_index]   = img->data[src_index];     // R
            flipped_data[dest_index+1] = img->data[src_index+1];   // G
            flipped_data[dest_index+2] = img->data[src_index+2];   // B
        }
    }
    
    free(img->data);
    img->data = flipped_data;
    printf("That was a successful flip! Feeling dizzy yet? 🤪\n");
}

void adjust_brightness(Image *img, int value) {
    printf("Let there be light! Or maybe a bit less, depending on your taste! 💡\n");
    for (int i = 0; i < img->width * img->height * 3; i++) {
        int new_value = img->data[i] + value;
        
        // Clamp values between 0 and 255
        if (new_value > 255) new_value = 255;
        if (new_value < 0) new_value = 0;

        img->data[i] = new_value;
    }
    printf("Brightness adjusted! Your image is now feeling *brighter* than an over-caffeinated squirrel! 🐿️☕\n");
}

void adjust_contrast(Image *img, float factor) {
    printf("Time for some contrast magic! 🎩✨\n");
    for (int i = 0; i < img->width * img->height * 3; i++) {
        int new_value = (int)((img->data[i] - 128) * factor + 128);
        
        // Clamp values between 0 and 255
        if (new_value > 255) new_value = 255;
        if (new_value < 0) new_value = 0;

        img->data[i] = new_value;
    }
    printf("Contrast adjusted! Your image has never looked so sharp! 🖼️😎\n");
}

void save_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Uh-oh! Seems like I can't save the image. It's gone to a better place! 😢\n");
        return;
    }

    // Write a simple PPM header
    fprintf(file, "P6\n%d %d\n255\n", img->width, img->height);
    fwrite(img->data, 3, img->width * img->height, file);
    
    fclose(file);
    printf("Huzzah! The image is saved! 🎉📂\n");
}

void free_image(Image *img) {
    free(img->data);
    free(img);
    printf("The images are returned to the digital void. 🕳️👻\n");
}

int main() {
    printf("Welcome to the most zany image processing program ever! 🎊🤪 Let's get started!\n");

    Image *img = load_image("input.ppm");
    if (!img) return EXIT_FAILURE;

    flip_image(img);
    adjust_brightness(img, 30);  // Brightness up by 30
    adjust_contrast(img, 1.2);    // Increase contrast by 20%
    
    save_image("output.ppm", img);

    free_image(img);
    printf("Goodbye! May your pixels be merry and bright! 🌈✨\n");
    return EXIT_SUCCESS;
}