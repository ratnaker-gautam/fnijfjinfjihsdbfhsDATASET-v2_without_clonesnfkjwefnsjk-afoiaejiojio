//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAMES 10
#define MAX_COLOR_CODES 100

struct color_name {
    char *name;
    char *hex_code;
};

struct color_code {
    char *name;
    char *hex_code;
};

void read_color_names(struct color_name *color_names) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("color_names.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open color_names.txt file\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        if (i >= MAX_COLOR_NAMES) {
            printf("Error: Too many color names in color_names.txt file\n");
            exit(1);
        }
        color_names[i].name = strdup(line);
        color_names[i].hex_code = NULL;
        i++;
    }

    fclose(fp);
}

void read_color_codes(struct color_code *color_codes, struct color_name *color_names) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("color_codes.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open color_codes.txt file\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        if (i >= MAX_COLOR_CODES) {
            printf("Error: Too many color codes in color_codes.txt file\n");
            exit(1);
        }
        char *name_ptr = strchr(line, ':');
        if (name_ptr == NULL) {
            printf("Error: Invalid color code in color_codes.txt file\n");
            exit(1);
        }
        *name_ptr = '\0';
        color_codes[i].name = strdup(line);
        color_codes[i].hex_code = strdup(name_ptr + 1);
        i++;
    }

    fclose(fp);
}

int main() {
    struct color_name color_names[MAX_COLOR_NAMES];
    struct color_code color_codes[MAX_COLOR_CODES];

    read_color_names(color_names);
    read_color_codes(color_codes, color_names);

    char *input_color_name;
    printf("Enter a color name: ");
    scanf("%s", input_color_name);

    int color_code_index = -1;
    for (int i = 0; i < MAX_COLOR_CODES; i++) {
        if (strcmp(color_codes[i].name, input_color_name) == 0) {
            color_code_index = i;
            break;
        }
    }

    if (color_code_index == -1) {
        printf("Error: Invalid color name\n");
    } else {
        printf("The hex code for %s is %s\n", input_color_name, color_codes[color_code_index].hex_code);
    }

    return 0;
}