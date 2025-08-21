//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7
#define NUM_COLORS 16

typedef struct {
    char *name;
    unsigned char code[MAX_CODE_LENGTH];
} Color;

Color colors[NUM_COLORS] = {
    {"black", {0x00}},
    {"maroon", {0x5B}},
    {"green", {0x7C}},
    {"olive", {0x7D}},
    {"navy", {0x7E}},
    {"purple", {0x7F}},
    {"teal", {0x80}},
    {"silver", {0x81}},
    {"gray", {0x82}},
    {"red", {0x83}},
    {"lime", {0x84}},
    {"yellow", {0x85}},
    {"blue", {0x86}},
    {"fuchsia", {0x87}},
    {"aqua", {0x88}},
    {"white", {0x89}}
};

int main() {
    char input[256];
    int i;

    printf("Enter a color name or code: ");
    fgets(input, sizeof(input), stdin);

    if (input[0] == '#') {
        // Convert hex code to RGB values
        for (i = 0; i < MAX_CODE_LENGTH; i++) {
            if (i >= strlen(input) ||!isxdigit(input[i])) {
                printf("Invalid code format.\n");
                return 1;
            }
            if (i == 0 && input[i] == '#')
                continue;
            unsigned char c = toupper(input[i]) - '0';
            if (c > 9)
                c -= 7;
            colors[NUM_COLORS - 1].code[i] = c;
        }
    } else {
        // Look up color by name
        for (i = 0; i < NUM_COLORS; i++) {
            if (strcmp(input, colors[i].name) == 0) {
                printf("RGB code: #%02X%02X%02X\n", colors[i].code[0], colors[i].code[1], colors[i].code[2]);
                return 0;
            }
        }
        printf("Color not found.\n");
        return 1;
    }

    printf("RGB code: #%02X%02X%02X\n", colors[NUM_COLORS - 1].code[0], colors[NUM_COLORS - 1].code[1], colors[NUM_COLORS - 1].code[2]);

    return 0;
}