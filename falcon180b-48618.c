//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 80

void print_header(char *title) {
    int i;
    for (i = 0; i < MAX_COLS; i++) {
        printf("-");
    }
    printf("\n");
    printf("| %s |\n", title);
    for (i = 0; i < MAX_COLS; i++) {
        printf("-");
    }
    printf("\n");
}

void print_row(int row, char *text) {
    int i;
    for (i = 0; i < MAX_COLS; i++) {
        printf(" ");
    }
    printf("%d. %s\n", row, text);
}

int main() {
    srand(time(NULL));
    int num_scenes = rand() % 10 + 5;
    char *scene_titles[num_scenes];
    int scene_lengths[num_scenes];

    int i;
    for (i = 0; i < num_scenes; i++) {
        scene_titles[i] = malloc(sizeof(char) * 50);
        sprintf(scene_titles[i], "Act %d, Scene %d", i / 5 + 1, i % 5 + 1);
        scene_lengths[i] = rand() % 50 + 10;
    }

    print_header("Romeo and Juliet Pattern Printing Example");

    int row = 1;
    int col = 0;
    int max_cols = 0;

    for (i = 0; i < num_scenes; i++) {
        int scene_rows = (scene_lengths[i] - 2) / (MAX_COLS - 3) + 3;
        if (scene_rows > MAX_ROWS) {
            scene_rows = MAX_ROWS;
        }
        if (col + scene_rows * (MAX_COLS - 3) > MAX_COLS) {
            printf("\n");
            row += scene_rows;
            col = 0;
        }
        if (scene_rows > max_cols) {
            max_cols = scene_rows;
        }
        print_row(row, scene_titles[i]);
        row += scene_rows;
        col += scene_rows * (MAX_COLS - 3);
    }

    printf("\n");

    for (i = 0; i < max_cols; i++) {
        printf("-");
    }
    printf("\n");

    return 0;
}