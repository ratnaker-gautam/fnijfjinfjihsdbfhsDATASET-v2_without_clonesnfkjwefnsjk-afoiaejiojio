//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: future-proof
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Color;

void print_color(const Color* color) {
    printf("R: %u, G: %u, B: %u\n", color->r, color->g, color->b);
}

Color rgb_to_hsv(const Color rgb) {
    Color hsv;
    float min, max, delta;

    min = (rgb.r < rgb.g) ? rgb.r : rgb.g;
    min = (min < rgb.b) ? min : rgb.b;

    max = (rgb.r > rgb.g) ? rgb.r : rgb.g;
    max = (max > rgb.b) ? max : rgb.b;

    hsv.r = (uint8_t)((max + min) * 0.5 * 255);
    hsv.g = (uint8_t)(((max + min) / 2 - (min > max ? max : min) / 2) * 60.0 * 255 / 360.0);
    hsv.b = (uint8_t)((max == min) ? hsv.r : (max > min) ? rgb.b : rgb.r);

    return hsv;
}

Color bitwise_operations(const Color color) {
    Color result;

    result.r = color.r & ~0x55; // Clear bit 3 and bit 4
    result.r |= color.r << 3; // Move bit 1 to bit 3 and bit 2 to bit 4

    result.g = color.g | (color.b >> 5); // Set bit 5 in green and copy bit 6-7 from blue
    result.g &= ~0x80; // Clear bit 7 in green

    result.b = color.b & 0x1F; // Keep only first 5 bits of blue
    result.b <<= 3; // Move the first 5 bits of blue to the right by 3 positions
    result.b |= color.b >> 3; // Merge the first 5 bits with the last 3 bits of blue

    return result;
}

int main() {
    Color original = {.r = 0x3F, .g = 0x5A, .b = 0x80};
    Color hsv_color, result_color;

    print_color(&original);

    hsv_color = rgb_to_hsv(original);
    printf("Original RGB to HSV:\n");
    print_color(&hsv_color);

    result_color = bitwise_operations(original);
    printf("\nOriginal RGB bitwise operations:\n");
    print_color(&result_color);

    return 0;
}