//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

// Function declarations
void invert_colors(SDL_Surface* surface);
void to_grayscale(SDL_Surface* surface);
void save_image(SDL_Surface* surface, const char* file_name);
void show_error(const char* msg);

// Entry point of the program
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_image.bmp> <output_image.bmp>\n", argv[0]);
        return 1;
    }

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        show_error("SDL_Init failed");
        return 1;
    }

    // Load the image
    SDL_Surface* image = SDL_LoadBMP(argv[1]);
    if (!image) {
        show_error("Could not load image!");
        return 1;
    }

    printf("Loaded image: %s\n", argv[1]);
    
    // Display options for editing
    printf("Select an option:\n");
    printf("1. Invert Colors\n");
    printf("2. Convert to Grayscale\n");
    printf("3. Quit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            invert_colors(image);
            printf("Colors inverted!\n");
            break;
        case 2:
            to_grayscale(image);
            printf("Converted to grayscale!\n");
            break;
        case 3:
            printf("Quitting...\n");
            SDL_FreeSurface(image);
            SDL_Quit();
            return 0;
        default:
            printf("Invalid choice!\n");
    }

    // Save the edited image
    save_image(image, argv[2]);

    // Cleaning up
    SDL_FreeSurface(image);
    SDL_Quit();
    printf("Image saved as: %s\n", argv[2]);
    return 0;
}

// Function to invert colors of the image
void invert_colors(SDL_Surface* surface) {
    SDL_LockSurface(surface);
    Uint32* pixels = (Uint32*)surface->pixels;
    for (int y = 0; y < surface->h; y++) {
        for (int x = 0; x < surface->w; x++) {
            Uint32 pixel = pixels[y * surface->w + x];
            Uint8 r, g, b;
            SDL_GetRGB(pixel, surface->format, &r, &g, &b);
            // Inverting the colors
            pixels[y * surface->w + x] = SDL_MapRGB(surface->format, 255 - r, 255 - g, 255 - b);
        }
    }
    SDL_UnlockSurface(surface);
}

// Function to convert the image to grayscale
void to_grayscale(SDL_Surface* surface) {
    SDL_LockSurface(surface);
    Uint32* pixels = (Uint32*)surface->pixels;
    for (int y = 0; y < surface->h; y++) {
        for (int x = 0; x < surface->w; x++) {
            Uint32 pixel = pixels[y * surface->w + x];
            Uint8 r, g, b;
            SDL_GetRGB(pixel, surface->format, &r, &g, &b);
            // Calculate grayscale value
            Uint8 gray = (Uint8)(0.299 * r + 0.587 * g + 0.114 * b);
            pixels[y * surface->w + x] = SDL_MapRGB(surface->format, gray, gray, gray);
        }
    }
    SDL_UnlockSurface(surface);
}

// Function to save the image
void save_image(SDL_Surface* surface, const char* file_name) {
    if (SDL_SaveBMP(surface, file_name) != 0) {
        show_error("Failed to save the image!");
    }
}

// Function to show error message
void show_error(const char* msg) {
    fprintf(stderr, "Error: %s\n", msg);
}