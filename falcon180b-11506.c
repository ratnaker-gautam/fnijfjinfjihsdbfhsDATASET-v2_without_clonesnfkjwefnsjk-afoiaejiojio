//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[1000];
    char output[1000];
    char hex_output[1000];
    int i, j, k;
    int len;
    int is_hex = 0;

    printf("Enter a color code: ");
    fgets(input, 1000, stdin);
    len = strlen(input);

    // Remove leading and trailing whitespaces
    for (i = 0; i < len; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            len--;
        }
    }

    // Check if the input is a hexadecimal color code
    if (len == 7 && input[0] == '#') {
        for (i = 1; i < len; i++) {
            if (!isxdigit(input[i])) {
                is_hex = 0;
                break;
            }
        }
    }

    // Convert the color code to RGB values
    if (is_hex) {
        sprintf(hex_output, "0x%s", input);
        sscanf(hex_output, "#%02x%02x%02x", &output[0], &output[1], &output[2]);
    } else {
        sscanf(input, "#%02x%02x%02x", &output[0], &output[1], &output[2]);
    }

    // Convert RGB values to other color formats
    printf("RGB: %02x%02x%02x\n", output[0], output[1], output[2]);
    printf("HSL: %d, %d, %d\n", (int)((double)output[0] / 255 * 360), (int)((double)output[1] / 255 * 100), (int)((double)output[2] / 255 * 100));
    printf("HSV: %d, %d, %d\n", (int)((double)output[0] / 255 * 360), (int)((double)output[1] / 255 * 100), (int)((double)output[2] / 255 * 100));

    return 0;
}