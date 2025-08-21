//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    char pattern;
} Pattern;

void print_pattern(Pattern *pattern, int x, int y) {
    if (pattern->height <= 0 || pattern->width <= 0) {
        return;
    }

    for (int i = 0; i < pattern->width; i++) {
        for (int j = 0; j < pattern->height; j++) {
            if ((i % 2 == 0 && j % 2 == 0) || (i % 2 != 0 && j % 2 != 0)) {
                printf("%c", pattern->pattern);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    if (pattern->height > 2 && pattern->width > 2) {
        Pattern *new_pattern = (Pattern *)malloc(sizeof(Pattern));
        new_pattern->width = pattern->width / 2;
        new_pattern->height = pattern->height / 2;
        new_pattern->pattern = pattern->pattern;
        print_pattern(new_pattern, x + new_pattern->width, y + new_pattern->height);
        free(new_pattern);

        new_pattern = (Pattern *)malloc(sizeof(Pattern));
        new_pattern->width = pattern->width / 2;
        new_pattern->height = pattern->height / 2;
        new_pattern->pattern = pattern->pattern;
        print_pattern(new_pattern, x, y + new_pattern->height);
        free(new_pattern);
    }
}

int main() {
    Pattern pattern;
    pattern.width = 16;
    pattern.height = 8;
    pattern.pattern = '*';

    printf("Base pattern:\n");
    print_pattern(&pattern, 0, 0);

    return 0;
}