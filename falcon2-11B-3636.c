//Falcon2-11B DATASET v1.0 Category: Image to ASCII art converter ; Style: random
#include <stdio.h>

int main() {
    // Function to convert C Image to ASCII Art
    void imageToASCII(char *image) {
        int height = 0, width = 0, color = 0;

        while (*image!= '\0') {
            if (*image == ',') {
                height++;
            }
            else if (*image == '*') {
                width++;
            }
            else if (*image == '[') {
                color = *image;
            }
            image++;
        }

        // Convert the C Image into ASCII Art
        char* asciiArt = (char*)malloc(width * height * sizeof(char));

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (*image == ',') {
                    asciiArt[i * width + j] = '.';
                }
                else if (*image == '*') {
                    asciiArt[i * width + j] = '*';
                }
                else if (*image == '[') {
                    asciiArt[i * width + j] = '[';
                }
                image++;
            }
        }

        // Print the ASCII Art
        printf("ASCII Art: %s\n", asciiArt);

        // Free memory
        free(asciiArt);
    }

    // Test the function
    char image[] = "3,4,*[#]";
    imageToASCII(image);

    return 0;
}