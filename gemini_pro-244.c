//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Watson, fetch me the image!
unsigned char *fetch_image(const char *filename, int *width, int *height) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Elementary, my dear Watson! I cannot open the image file.\n");
        return NULL;
    }

    // Let us examine the image header to deduce its dimensions.
    unsigned char header[18];
    if (fread(header, 1, 18, file) != 18) {
        fprintf(stderr, "The image header appears to be corrupted. We must investigate further.\n");
        fclose(file);
        return NULL;
    }

    // I believe the width and height of the image are stored in the header, my dear Watson.
    *width = header[12] + (header[13] << 8);
    *height = header[14] + (header[15] << 8);

    // Now, let us allocate memory to store the image data.
    unsigned char *data = malloc(*width * *height);
    if (!data) {
        fprintf(stderr, "Unfortunately, we have run out of memory. Our investigation must be postponed.\n");
        fclose(file);
        return NULL;
    }

    // Time to load the image data into our buffer.
    if (fread(data, 1, *width * *height, file) != *width * *height) {
        fprintf(stderr, "The image data seems to be incomplete. It appears that our investigation has hit a dead end.\n");
        free(data);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return data;
}

// My dear Watson, I believe we can now translate the image into an ASCII representation.
char *image_to_ascii(const unsigned char *data, int width, int height) {
    // Let us create a buffer to store the ASCII representation.
    char *ascii = malloc(width * height);
    if (!ascii) {
        fprintf(stderr, "Elementary, my dear Watson! I cannot allocate memory for the ASCII representation.\n");
        return NULL;
    }

    // Now, let us iterate over each pixel and determine its corresponding ASCII character.
    for (int i = 0; i < width * height; i++) {
        // The brightness of each pixel can be represented by a range of ASCII characters.
        switch (data[i]) {
            case 0:
                ascii[i] = '@';
                break;
            case 1:
                ascii[i] = '%';
                break;
            case 2:
                ascii[i] = '#';
                break;
            case 3:
                ascii[i] = '*';
                break;
            case 4:
                ascii[i] = '+';
                break;
            case 5:
                ascii[i] = '=';
                break;
            case 6:
                ascii[i] = '-';
                break;
            case 7:
                ascii[i] = ':';
                break;
            case 8:
                ascii[i] = '.';
                break;
            case 9:
                ascii[i] = ' ';
                break;
            default:
                ascii[i] = ' ';
                break;
        }
    }

    return ascii;
}

// Watson, it is time to display the ASCII representation of the image.
void display_ascii(const char *ascii, int width, int height) {
    // Let us iterate over each row and column of the ASCII representation and print it to the console.
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii[i * width + j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    // Watson, I must ask you to provide me with the name of the image file.
    if (argc < 2) {
        fprintf(stderr, "Elementary, my dear Watson! You must provide me with the name of the image file.\n");
        return 1;
    }

    // Let us fetch the image data and determine its dimensions.
    int width, height;
    unsigned char *data = fetch_image(argv[1], &width, &height);
    if (!data) {
        return 1;
    }

    // Now, let us translate the image into an ASCII representation.
    char *ascii = image_to_ascii(data, width, height);
    if (!ascii) {
        free(data);
        return 1;
    }

    // Finally, let us display the ASCII representation of the image.
    display_ascii(ascii, width, height);

    // Watson, our investigation is complete. We have successfully converted the image into an ASCII representation.
    free(data);
    free(ascii);
    return 0;
}