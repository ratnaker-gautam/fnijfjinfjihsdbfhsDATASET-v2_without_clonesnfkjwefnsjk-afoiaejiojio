//Falcon2-11B DATASET v1.0 Category: Color Code Converter ; Style: synchronous
#include <stdio.h>
#include <string.h>

// Function to convert hexadecimal color code to RGB
void hex2rgb(const char* hex, int* r, int* g, int* b) {
    *r = *g = *b = 0; // Initialize RGB values to 0

    int len = strlen(hex); // Get length of hex code

    for (int i = 0; i < len; i += 2) {
        char c = hex[i]; // Get current character

        if (c >= '0' && c <= '9') { // Check if character is a digit
            c = c - '0'; // Convert character to decimal
        } else if (c >= 'A' && c <= 'F') { // Check if character is a hexadecimal letter
            c = c - 'A' + 10; // Convert character to decimal
        } else if (c >= 'a' && c <= 'f') { // Check if character is a lowercase hexadecimal letter
            c = c - 'a' + 10; // Convert character to decimal
        } else { // Character is not a digit or hexadecimal letter
            return; // Return if invalid character
        }

        switch (i % 3) {
            case 0: // RGB Red
                *r += c * 16;
                break;
            case 1: // RGB Green
                *g += c * 16;
                break;
            case 2: // RGB Blue
                *b += c * 16;
                break;
            default: // Invalid case
                return;
        }
    }
}

int main() {
    char hex[6];
    printf("Enter hexadecimal color code: ");
    fgets(hex, sizeof(hex), stdin);

    if (strlen(hex)!= 6) {
        printf("Invalid hexadecimal color code!\n");
        return 1;
    }

    int r, g, b;
    hex2rgb(hex, &r, &g, &b);

    printf("RGB values: R=%d, G=%d, B=%d\n", r, g, b);

    return 0;
}