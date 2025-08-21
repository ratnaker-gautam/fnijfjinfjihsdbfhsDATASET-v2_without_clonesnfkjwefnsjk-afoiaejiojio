//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

unsigned char image[HEIGHT][WIDTH][3]; // RGB Image array

void initialize_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j][0] = (i % 256); // Red (R)
            image[i][j][1] = (j % 256); // Green (G)
            image[i][j][2] = 0;          // Blue (B)
        }
    }
}

void print_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("(%d, %d, %d) ", image[i][j][0], image[i][j][1], image[i][j][2]);
        }
        printf("\n");
    }
}

void invert_colors() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j][0] = 255 - image[i][j][0]; // Invert Red
            image[i][j][1] = 255 - image[i][j][1]; // Invert Green
            image[i][j][2] = 255 - image[i][j][2]; // Invert Blue
        }
    }
}

void grayscale_image() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            unsigned char gray = (image[i][j][0] + image[i][j][1] + image[i][j][2]) / 3; // Average
            image[i][j][0] = gray; // Set Red
            image[i][j][1] = gray; // Set Green
            image[i][j][2] = gray; // Set Blue
        }
    }
}

void save_image_to_file(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error opening file for output\n");
        return;
    }
    unsigned char header[54] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0,
        WIDTH, 0, 0, 0, HEIGHT, 0, 0, 0, 1, 0, 24, 0
    };
    int size_data = WIDTH * HEIGHT * 3;
    int file_size = size_data + 54;
    
    header[2] = (unsigned char)(file_size);
    header[3] = (unsigned char)(file_size >> 8);
    header[4] = (unsigned char)(file_size >> 16);
    header[5] = (unsigned char)(file_size >> 24);
    
    fwrite(header, sizeof(unsigned char), 54, f);
    fwrite(image, sizeof(unsigned char), size_data, f);
    fclose(f);
}

int main() {
    initialize_image();
    printf("\nOriginal Image:\n");
    print_image();

    char command;
    
    while (1) {
        printf("\nOptions:\n");
        printf("1. Invert Colors (I)\n");
        printf("2. Grayscale (G)\n");
        printf("3. Save Image (S)\n");
        printf("4. Print Image (P)\n");
        printf("5. Exit (E)\n");
        printf("Select an option: ");
        scanf(" %c", &command);

        switch (command) {
            case 'I':
            case 'i':
                invert_colors();
                printf("\nColors inverted.\n");
                break;

            case 'G':
            case 'g':
                grayscale_image();
                printf("\nImage converted to grayscale.\n");
                break;

            case 'S':
            case 's':
                save_image_to_file("output.bmp");
                printf("\nImage saved as output.bmp.\n");
                break;

            case 'P':
            case 'p':
                print_image();
                break;

            case 'E':
            case 'e':
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid option! Try again.\n");
        }
    }
    
    return 0;
}