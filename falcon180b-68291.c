//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7
#define MAX_CODE_SIZE (1 << MAX_CODE_LENGTH)
#define MAX_CODE_MASK (MAX_CODE_SIZE - 1)

typedef struct {
    char *name;
    int code;
} ColorCode;

ColorCode color_codes[] = {
    {"Black", 0},
    {"Maroon", 1},
    {"Green", 2},
    {"Olive", 3},
    {"Navy", 4},
    {"Purple", 5},
    {"Teal", 6},
    {"Gray", 7},
    {"Silver", 8},
    {"Red", 9},
    {"Lime", 10},
    {"Yellow", 11},
    {"Blue", 12},
    {"Fuchsia", 13},
    {"Aqua", 14},
    {"White", 15}
};

int num_color_codes = sizeof(color_codes) / sizeof(ColorCode);

int get_code(char *name) {
    int i;
    for (i = 0; i < num_color_codes; i++) {
        if (strcmp(name, color_codes[i].name) == 0) {
            return color_codes[i].code;
        }
    }
    return -1;
}

char *get_name(int code) {
    int i;
    for (i = 0; i < num_color_codes; i++) {
        if (color_codes[i].code == code) {
            return color_codes[i].name;
        }
    }
    return "Invalid";
}

int main() {
    char input[MAX_CODE_LENGTH + 1];
    int code;
    printf("Enter a color code (max %d characters): ", MAX_CODE_LENGTH);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
    code = get_code(input);
    if (code == -1) {
        printf("Invalid color code: %s\n", input);
    } else {
        printf("Color code: %s (%d)\n", get_name(code), code);
    }
    return 0;
}