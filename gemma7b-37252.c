//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define a function to convert a pixel to ASCII art
    int pixel_to_ascii(int r, int g, int b)
    {
        // Convert the RGB values to a grayscale value
        int gray = (r + g + b) / 3;

        // Map the grayscale value to an ASCII character
        switch (gray)
        {
            case 0:
                return ' ';
            case 1:
                return '.';
            case 2:
                return ',';
            case 3:
                return 'o';
            case 4:
                return 'a';
            case 5:
                return 'O';
            default:
                return 'x';
        }
    }

    // Get the image file name from the user
    char image_file[256];
    printf("Enter the image file name: ");
    scanf("%s", image_file);

    // Open the image file
    FILE *image_file_ptr = fopen(image_file, "r");

    // Get the image width and height
    int width, height;
    fscanf(image_file_ptr, "%d %d", &width, &height);

    // Allocate memory for the ASCII art
    char *ascii_art = malloc(height * width * 2);

    // Convert the image pixels to ASCII art
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int r, g, b;
            fscanf(image_file_ptr, "%d %d %d ", &r, &g, &b);
            ascii_art[y * width + x] = pixel_to_ascii(r, g, b);
        }
    }

    // Print the ASCII art
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            printf("%c ", ascii_art[y * width + x]);
        }
        printf("\n");
    }

    // Free the memory
    free(ascii_art);

    // Close the image file
    fclose(image_file_ptr);

    return 0;
}