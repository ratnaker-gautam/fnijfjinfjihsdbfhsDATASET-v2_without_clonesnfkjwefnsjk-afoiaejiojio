//MISTRAL-7B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 15
#define WIDTH 15

void print_triangle(int direction) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 ||
                j == 0 || j == WIDTH - 1 ||
                (i > 0 && i < HEIGHT - 1 && j > 0 && j < WIDTH - 1 &&
                 (direction == 1 && (j < WIDTH / 2 || i > WIDTH / 2) ||
                  direction == 2 && (j > WIDTH / 2 || i < WIDTH / 2)))) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int direction = 1, user_input;
    srand(time(NULL));

    while (1) {
        system("clear");
        print_triangle(direction);

        printf("\nPress 1 to change triangle direction to right or 2 to change it to left: ");
        scanf("%d", &user_input);

        if (user_input == 1) {
            direction = 2;
        } else if (user_input == 2) {
            direction = 1;
        } else {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        system("pause");
    }

    return 0;
}