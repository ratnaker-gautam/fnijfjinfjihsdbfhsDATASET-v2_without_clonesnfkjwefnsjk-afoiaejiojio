//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Simple Image Structure for PPM Format
typedef struct {
    int width;
    int height;
    unsigned char* data; // RGB data
} Image;

// Functions Declarations
Image* load_ppm(const char* filename);
void save_ppm(const char* filename, Image* image);
void free_image(Image* image);
void surprise_filter(Image* image);
void print_menu();
int get_user_choice();

int main() {
    printf("🎉 Welcome to the Surprising Image Editor! 🎉\n");
    
    Image* image = load_ppm("input.ppm");
    if (!image) {
        printf("😱 Failed to load image!\n");
        return 1;
    }

    int choice;
    do {
        print_menu();
        choice = get_user_choice();
        switch (choice) {
            case 1:
                surprise_filter(image);
                printf("✨ Filter applied! ✨\n");
                break;
            case 2:
                save_ppm("output.ppm", image);
                printf("📸 Saved to output.ppm! 📸\n");
                break;
            case 0:
                printf("👋 Exiting the Surprising Image Editor!\n");
                break;
            default:
                printf("🤔 Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    free_image(image);
    return 0;
}

Image* load_ppm(const char* filename) {
    printf("📥 Loading image from %s... \n", filename);
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return NULL;
    }

    char header[3];
    fscanf(file, "%2s", header);
    if (strcmp(header, "P6") != 0) {
        fclose(file);
        return NULL;
    }

    Image* img = (Image*)malloc(sizeof(Image));
    fscanf(file, "%d %d", &img->width, &img->height);
    int max_val;
    fscanf(file, "%d", &max_val);
    fgetc(file); // Skip the newline

    img->data = (unsigned char*)malloc(3 * img->width * img->height);
    fread(img->data, 1, 3 * img->width * img->height, file);
    fclose(file);
    return img;
}

void save_ppm(const char* filename, Image* image) {
    printf("📤 Saving image to %s... \n", filename);
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("😱 Unable to save the image!\n");
        return;
    }

    fprintf(file, "P6\n%d %d\n255\n", image->width, image->height);
    fwrite(image->data, 1, 3 * image->width * image->height, file);
    fclose(file);
}

void free_image(Image* image) {
    free(image->data);
    free(image);
}

void surprise_filter(Image* image) {
    printf("🎉 Applying Surprise Filter! 🎉\n");
    for (int i = 0; i < image->width * image->height * 3; i += 3) {
        // Invert colors for a surprise effect!
        image->data[i] = 255 - image->data[i];     // Red
        image->data[i + 1] = 255 - image->data[i + 1]; // Green
        image->data[i + 2] = 255 - image->data[i + 2]; // Blue
    }
}

void print_menu() {
    printf("\n😲 What would you like to do?\n");
    printf("1. Apply Surprise Filter 🎨\n");
    printf("2. Save Edited Image 📁\n");
    printf("0. Exit 👋\n");
}

int get_user_choice() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}