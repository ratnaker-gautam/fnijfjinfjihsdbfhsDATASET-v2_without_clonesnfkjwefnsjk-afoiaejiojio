//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 256

typedef struct {
    char name[20];
    int r, g, b;
} Color;

int main() {
    FILE *fp;
    Color colors[MAX_COLORS];
    int num_colors = 0;
    char line[1024];
    char *token;

    fp = fopen("colors.txt", "r");
    if (fp == NULL) {
        printf("Error opening colors.txt!\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }
        strncpy(colors[num_colors].name, token, sizeof(colors[num_colors].name));
        colors[num_colors].r = atoi(strtok(NULL, ","));
        colors[num_colors].g = atoi(strtok(NULL, ","));
        colors[num_colors].b = atoi(strtok(NULL, ","));
        num_colors++;
    }

    fclose(fp);

    printf("Enter a color name or code (e.g. red, #ff0000): ");
    fgets(line, sizeof(line), stdin);

    token = strtok(line, ",");
    if (token == NULL || strcmp(token, "#")!= 0) {
        int i;
        for (i = 0; i < num_colors; i++) {
            if (strcmp(colors[i].name, token) == 0) {
                printf("Color code: #%02x%02x%02x\n", colors[i].r, colors[i].g, colors[i].b);
                return 0;
            }
        }
        printf("Color not found!\n");
        return 1;
    }

    token = strtok(NULL, ",");
    int r = atoi(token);
    token = strtok(NULL, ",");
    int g = atoi(token);
    token = strtok(NULL, ",");
    int b = atoi(token);

    printf("Color code: #%02x%02x%02x\n", r, g, b);

    return 0;
}