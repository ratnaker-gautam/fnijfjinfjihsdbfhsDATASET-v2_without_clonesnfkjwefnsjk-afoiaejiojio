//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void hex_to_rgb(const char *hex, int *r, int *g, int *b) {
    if (hex[0] == '#') {
        hex++;
    }
    sscanf(hex, "%2x%2x%2x", r, g, b);
}

void rgb_to_hex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void convert_colors() {
    char input[20];
    char output[20];
    int r, g, b;
    char action;
    
    printf("In the wastelands of coding, light is all that remains...\n");
    
    while (1) {
        printf("Do you wish to convert (H)ex to (R)GB or (E)xit? ");
        action = getchar();
        getchar(); // consume the new line

        if (toupper(action) == 'E') {
            printf("The end is near. Farewell...\n");
            break;
        }

        switch (toupper(action)) {
            case 'H':
                printf("Enter hex color code (e.g., #ff5733): ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // remove newline
                hex_to_rgb(input, &r, &g, &b);
                printf("Converted RGB: (%d, %d, %d)\n", r, g, b);
                break;
                
            case 'R':
                printf("Enter RGB values (e.g., 255 87 51): ");
                fscanf(stdin, "%d %d %d", &r, &g, &b);
                rgb_to_hex(r, g, b, output);
                printf("Converted Hex: %s\n", output);
                break;

            default:
                printf("In the shadow of the apocalypse, we must heed the call to correct.\n");
                break;
        }
    }
}

int main() {
    printf("Amidst the remnants of civilization, the Color Code Converter awakens...\n");
    
    convert_colors();

    printf("Returning to the depths of the wasteland...\n");
    
    return 0;
}