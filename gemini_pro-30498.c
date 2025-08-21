//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color code structure
typedef struct {
    char *name;
    int red;
    int green;
    int blue;
} ColorCode;

// Define an array of color codes
ColorCode color_codes[] = {
    {"black", 0, 0, 0},
    {"white", 255, 255, 255},
    {"red", 255, 0, 0},
    {"green", 0, 255, 0},
    {"blue", 0, 0, 255},
    {"yellow", 255, 255, 0},
    {"magenta", 255, 0, 255},
    {"cyan", 0, 255, 255},
    {"orange", 255, 165, 0},
    {"purple", 128, 0, 128},
    {"brown", 165, 42, 42},
    {"gray", 128, 128, 128},
    {"pink", 255, 192, 203},
    {"turquoise", 48, 213, 200},
    {"gold", 255, 215, 0},
    {"silver", 192, 192, 192},
    {"bronze", 205, 127, 50},
    {"navy", 0, 0, 128},
    {"maroon", 128, 0, 0},
    {"olive", 128, 128, 0},
    {"lime", 0, 255, 0},
    {"teal", 0, 128, 128},
    {"indigo", 75, 0, 130},
    {"violet", 238, 130, 238},
    {"raspberry", 227, 11, 92},
    {"emerald", 80, 200, 120},
    {"sapphire", 15, 82, 186},
    {"amber", 255, 191, 0},
    {"ruby", 255, 40, 40},
    {"emerald", 0, 255, 127},
    {"sapphire", 0, 127, 255},
    {"amethyst", 153, 102, 204},
    {"jade", 0, 168, 107},
    {"topaz", 255, 228, 181},
    {"garnet", 204, 51, 51},
    {"aquamarine", 127, 255, 212},
    {"peridot", 153, 204, 51},
    {"jasper", 214, 17, 17},
    {"onyx", 53, 56, 57},
    {"lapis", 38, 97, 156},
    {"malachite", 34, 139, 34},
    {"turquoise", 64, 224, 208},
    {"aventurine", 136, 153, 113},
    {"carnelian", 179, 27, 27},
    {"hematite", 102, 51, 0},
    {"moonstone", 236, 239, 241},
    {"opal", 240, 230, 140},
    {"peridot", 209, 226, 49},
    {"sapphire", 15, 82, 186},
    {"tanzanite", 144, 86, 167},
    {"tourmaline", 103, 66, 157},
    {"zircon", 224, 176, 136}
};

// Define the number of color codes
#define NUM_COLOR_CODES (sizeof(color_codes) / sizeof(ColorCode))

// Print the color code table
void print_color_code_table() {
    printf("Color Code Table\n");
    printf("-----------------------\n");
    for (int i = 0; i < NUM_COLOR_CODES; i++) {
        printf("%-10s: %3d %3d %3d\n", color_codes[i].name, color_codes[i].red, color_codes[i].green, color_codes[i].blue);
    }
}

// Get the color code by name
ColorCode *get_color_code_by_name(char *name) {
    for (int i = 0; i < NUM_COLOR_CODES; i++) {
        if (strcmp(name, color_codes[i].name) == 0) {
            return &color_codes[i];
        }
    }
    return NULL;
}

// Get the color code by RGB values
ColorCode *get_color_code_by_rgb(int red, int green, int blue) {
    for (int i = 0; i < NUM_COLOR_CODES; i++) {
        if (color_codes[i].red == red && color_codes[i].green == green && color_codes[i].blue == blue) {
            return &color_codes[i];
        }
    }
    return NULL;
}

// Convert a hex color code to RGB values
void hex_to_rgb(char *hex, int *red, int *green, int *blue) {
    *red = strtol(hex + 1, NULL, 16);
    *green = strtol(hex + 3, NULL, 16);
    *blue = strtol(hex + 5, NULL, 16);
}

// Convert a RGB color code to a hex color code
char *rgb_to_hex(int red, int green, int blue) {
    static char hex[7];
    sprintf(hex, "#%02X%02X%02X", red, green, blue);
    return hex;
}

// Main function
int main() {
    // Print the color code table
    print_color_code_table();

    // Get the color code by name
    ColorCode *color_code = get_color_code_by_name("red");
    if (color_code != NULL) {
        printf("The RGB values for %s are: %d, %d, %d\n", color_code->name, color_code->red, color_code->green, color_code->blue);
    } else {
        printf("Color code not found\n");
    }

    // Get the color code by RGB values
    color_code = get_color_code_by_rgb(255, 0, 0);
    if (color_code != NULL) {
        printf("The name for the RGB values %d, %d, %d is: %s\n", color_code->red, color_code->green, color_code->blue, color_code->name);
    } else {
        printf("Color code not found\n");
    }

    // Convert a hex color code to RGB values
    int red, green, blue;
    hex_to_rgb("#FF0000", &red, &green, &blue);
    printf("The RGB values for the hex color code #FF0000 are: %d, %d, %d\n", red, green, blue);

    // Convert a RGB color code to a hex color code
    char *hex = rgb_to_hex(255, 0, 0);
    printf("The hex color code for the RGB values 255, 0, 0 is: %s\n", hex);

    return 0;
}