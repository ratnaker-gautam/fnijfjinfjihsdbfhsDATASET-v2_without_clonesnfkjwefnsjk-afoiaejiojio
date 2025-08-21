//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: light-weight
#include <stdio.h>
#include <stdint.h>

#define WIDTH 5
#define HEIGHT 5

// Function prototypes
void print_image(uint8_t image[HEIGHT][WIDTH]);
void invert_image(uint8_t image[HEIGHT][WIDTH]);
void and_operation(uint8_t img1[HEIGHT][WIDTH], uint8_t img2[HEIGHT][WIDTH], uint8_t result[HEIGHT][WIDTH]);
void or_operation(uint8_t img1[HEIGHT][WIDTH], uint8_t img2[HEIGHT][WIDTH], uint8_t result[HEIGHT][WIDTH]);
void xor_operation(uint8_t img1[HEIGHT][WIDTH], uint8_t img2[HEIGHT][WIDTH], uint8_t result[HEIGHT][WIDTH]);

int main() {
    uint8_t image1[HEIGHT][WIDTH] = {
        {0, 1, 1, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 0, 1, 1, 0},
        {1, 0, 1, 0, 1},
        {0, 1, 0, 1, 1}
    };

    uint8_t image2[HEIGHT][WIDTH] = {
        {1, 0, 0, 1, 0},
        {0, 0, 1, 1, 0},
        {1, 1, 0, 0, 1},
        {0, 1, 0, 1, 0},
        {1, 0, 1, 0, 0}
    };

    uint8_t result[HEIGHT][WIDTH];

    printf("Image 1:\n");
    print_image(image1);

    printf("\nInverted Image 1:\n");
    invert_image(image1);
    print_image(image1);

    printf("\nImage 2:\n");
    print_image(image2);

    printf("\nAND Operation Result:\n");
    and_operation(image1, image2, result);
    print_image(result);
    
    printf("\nOR Operation Result:\n");
    or_operation(image1, image2, result);
    print_image(result);
    
    printf("\nXOR Operation Result:\n");
    xor_operation(image1, image2, result);
    print_image(result);

    return 0;
}

void print_image(uint8_t image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void invert_image(uint8_t image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = ~image[i][j] & 1; // Inverting the pixel
        }
    }
}

void and_operation(uint8_t img1[HEIGHT][WIDTH], uint8_t img2[HEIGHT][WIDTH], uint8_t result[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            result[i][j] = img1[i][j] & img2[i][j];
        }
    }
}

void or_operation(uint8_t img1[HEIGHT][WIDTH], uint8_t img2[HEIGHT][WIDTH], uint8_t result[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            result[i][j] = img1[i][j] | img2[i][j];
        }
    }
}

void xor_operation(uint8_t img1[HEIGHT][WIDTH], uint8_t img2[HEIGHT][WIDTH], uint8_t result[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            result[i][j] = img1[i][j] ^ img2[i][j];
        }
    }
}