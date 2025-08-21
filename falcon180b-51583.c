//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1000

typedef struct {
    char *name;
    int value;
} color_t;

color_t colors[] = {
    {"black", 0},
    {"white", 7},
    {"red", 1},
    {"green", 2},
    {"yellow", 3},
    {"blue", 4},
    {"magenta", 5},
    {"cyan", 6}
};

int num_colors = sizeof(colors) / sizeof(color_t);

int main(int argc, char *argv[]) {
    char input_line[MAX_LINE_LEN];
    char *token;
    int i, found = 0;

    printf("Enter a color code (e.g. #FF0000 or RED):\n");
    fgets(input_line, MAX_LINE_LEN, stdin);

    token = strtok(input_line, " ");
    if (token == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    while (token!= NULL) {
        for (i = 0; i < num_colors; i++) {
            if (strcmp(token, colors[i].name) == 0) {
                printf("The color code for %s is %d.\n", token, colors[i].value);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Invalid color name: %s\n", token);
        }

        token = strtok(NULL, " ");
    }

    return 0;
}