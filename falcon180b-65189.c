//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7
#define MAX_COLOR_NAMES 256
#define MAX_COLORS 16777216

typedef struct {
    char *name;
    int code;
} ColorName;

ColorName color_names[MAX_COLOR_NAMES];
int num_color_names = 0;

int main(int argc, char *argv[]) {
    int i, j, k;
    int code_length = 0;
    int max_code_value = 0;
    int num_colors = 0;
    int color_value = 0;
    char line[100];
    char *token;

    FILE *fp = fopen("colors.txt", "r");
    if (fp == NULL) {
        printf("Error opening colors.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",");
        if (token == NULL)
            continue;
        color_names[num_color_names].name = strdup(token);
        color_names[num_color_names++].code = 0;
        max_code_value = max_code_value < strlen(token)? strlen(token) : max_code_value;
    }

    fclose(fp);

    for (i = 0; i < num_color_names; i++) {
        for (j = 0; j < max_code_value; j++) {
            if (color_names[i].name[j] == '\0') {
                color_names[i].code |= 1 << (MAX_CODE_LENGTH - 1 - j);
                break;
            }
        }
    }

    for (i = 0; i < num_color_names; i++) {
        for (j = 0; j < MAX_CODE_LENGTH; j++) {
            if ((color_names[i].code >> j) & 1) {
                code_length = j + 1;
                break;
            }
        }
        if (code_length > MAX_CODE_LENGTH)
            code_length = MAX_CODE_LENGTH;
        num_colors += (1 << code_length);
    }

    printf("Total colors: %d\n", num_colors);

    return 0;
}