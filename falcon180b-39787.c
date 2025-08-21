//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1000
#define MAX_CODE 7
#define MAX_COLOR 100

typedef struct {
    char *code;
    char *color;
} ColorCode;

ColorCode color_codes[] = {
    {"\033[0m", "Reset"},
    {"\033[1m", "Bold"},
    {"\033[2m", "Dim"},
    {"\033[3m", "Italic"},
    {"\033[4m", "Underline"},
    {"\033[5m", "Blink"},
    {"\033[7m", "Reverse"},
    {"\033[30m", "Black"},
    {"\033[31m", "Red"},
    {"\033[32m", "Green"},
    {"\033[33m", "Yellow"},
    {"\033[34m", "Blue"},
    {"\033[35m", "Purple"},
    {"\033[36m", "Cyan"},
    {"\033[37m", "White"},
    {NULL, NULL}
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE];
    char code[MAX_CODE];
    int code_len;
    ColorCode *color;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE, file)!= NULL) {
        code_len = 0;
        color = color_codes;
        while (color->code!= NULL) {
            if (strncmp(line, color->code, strlen(color->code)) == 0) {
                printf("%s%s", color->color, line + strlen(color->code));
                break;
            }
            color++;
        }
        if (color->code == NULL) {
            printf("%s", line);
        }
    }

    fclose(file);

    return 0;
}