//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Function to convert hex color code to RGB
void hexToRGB(const char* hex, int* r, int* g, int* b) {
    if (hex[0] == '#') {
        hex++;
    }

    sscanf(hex, "%2x%2x%2x", r, g, b);
}

// Function to convert RGB to hex color code
char* rgbToHex(int r, int g, int b) {
    char* hex = (char*)malloc(7 * sizeof(char));
    sprintf(hex, "#%02x%02x%02x", r, g, b);
    return hex;
}

// Function to convert RGB to CMYK
void rgbToCMYK(int r, int g, int b, float* c, float* m, float* y, float* k) {
    float r_float = r / 255.0f;
    float g_float = g / 255.0f;
    float b_float = b / 255.0f;

    *k = 1.0f - r_float > 1.0f - g_float ? (1.0f - r_float) : (1.0f - g_float);
    *k = *k > (1.0f - b_float) ? *k : (1.0f - b_float);

    if (*k < 1.0f) {
        *c = (1.0f - r_float - *k) / (1.0f - *k);
        *m = (1.0f - g_float - *k) / (1.0f - *k);
        *y = (1.0f - b_float - *k) / (1.0f - *k);
    } else {
        *c = 0;
        *m = 0;
        *y = 0;
    }
}

// Function to convert CMYK to RGB
void cmykToRGB(float c, float m, float y, float k, int* r, int* g, int* b) {
    *r = (1.0f - c) * (1.0f - k) * 255.0f;
    *g = (1.0f - m) * (1.0f - k) * 255.0f;
    *b = (1.0f - y) * (1.0f - k) * 255.0f;
}

// Function to display color options
void displayMenu() {
    printf("=== Color Code Converter ===\n");
    printf("1. Hex to RGB\n");
    printf("2. RGB to Hex\n");
    printf("3. RGB to CMYK\n");
    printf("4. CMYK to RGB\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

// Main function
int main() {
    int choice;
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 5) {
            printf("Exiting the Color Code Converter. Farewell!\n");
            break;  // Exit the program
        }

        if (choice == 1) {
            char hex[7];
            int r, g, b;
            printf("Enter Hex Color Code (format: #RRGGBB): ");
            scanf("%s", hex);
            hexToRGB(hex, &r, &g, &b);
            printf("RGB: (%d, %d, %d)\n", r, g, b);
        } else if (choice == 2) {
            int r, g, b;
            printf("Enter RGB Values (e.g., 255 0 0): ");
            scanf("%d %d %d", &r, &g, &b);
            char* hex = rgbToHex(r, g, b);
            printf("Hex Color Code: %s\n", hex);
            free(hex);
        } else if (choice == 3) {
            int r, g, b;
            float c, m, y, k;
            printf("Enter RGB Values: ");
            scanf("%d %d %d", &r, &g, &b);
            rgbToCMYK(r, g, b, &c, &m, &y, &k);
            printf("CMYK: (%.2f, %.2f, %.2f, %.2f)\n", c, m, y, k);
        } else if (choice == 4) {
            float c, m, y, k;
            int r, g, b;
            printf("Enter CMYK Values: ");
            scanf("%f %f %f %f", &c, &m, &y, &k);
            cmykToRGB(c, m, y, k, &r, &g, &b);
            printf("RGB: (%d, %d, %d)\n", r, g, b);
        } else {
            printf("Invalid option, please try again.\n");
        }
    }
    
    return 0;
}