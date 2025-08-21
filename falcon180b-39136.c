//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: creative
#include <stdio.h>
#include <stdlib.h>

void print_stars(int count) {
    for (int i = 0; i < count; i++) {
        printf("*");
    }
}

void print_spaceship(int x, int y) {
    printf("\n");
    for (int i = 0; i < 5; i++) {
        printf(" ");
    }
    printf("*");
    for (int i = 0; i < 3; i++) {
        printf(" ");
    }
    printf("*");
    for (int i = 0; i < 5; i++) {
        printf(" ");
    }
    printf("\n");
}

int main() {
    int x = 0, y = 0, speed = 1, direction = 1;
    char input;

    while (1) {
        system("clear"); // clear the console
        printf("*");
        for (int i = 0; i < 40; i++) {
            print_stars(i * 2);
        }
        printf("\n");
        print_spaceship(x, y);
        printf("You are flying through space at %d units per second.\n", speed);
        printf("Press 'w' to increase speed,'s' to decrease speed.\n");
        printf("Press 'a' to turn left, 'd' to turn right.\n");
        printf("Press 'q' to quit.\n");
        scanf("%c", &input);

        if (input == 'w') {
            speed++;
        } else if (input =='s') {
            speed--;
        } else if (input == 'a') {
            direction--;
        } else if (input == 'd') {
            direction++;
        } else if (input == 'q') {
            break;
        }

        if (direction == 1) {
            x++;
        } else if (direction == 2) {
            x--;
        } else if (direction == 3) {
            y++;
        } else if (direction == 4) {
            y--;
        }

        if (x < 0) {
            x = 39;
        } else if (x > 39) {
            x = 0;
        }

        if (y < 0) {
            y = 19;
        } else if (y > 19) {
            y = 0;
        }
    }

    return 0;
}