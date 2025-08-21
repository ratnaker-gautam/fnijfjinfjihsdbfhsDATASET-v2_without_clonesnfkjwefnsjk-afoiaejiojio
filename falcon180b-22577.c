//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN_LEVEL 5

typedef struct {
    int x, y;
    char symbol;
} Cell;

Cell field[HEIGHT][WIDTH];

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            field[i][j].x = i;
            field[i][j].y = j;
            field[i][j].symbol = '.';
        }
    }
}

void draw() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", field[i][j].symbol);
        }
        printf("\n");
    }
}

void simulate_rain(int amount) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (field[i][j].symbol == '.') {
                if (field[i][j].y < MAX_RAIN_LEVEL) {
                    field[i][j].y++;
                    field[i][j].symbol = '*';
                }
            } else if (field[i][j].symbol == '*') {
                if (field[i][j].y > 0) {
                    field[i][j].y--;
                    field[i][j].symbol = '.';
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    int rain_amount;
    while (1) {
        system("clear");
        draw();
        printf("Press 1 to simulate rain.\n");
        printf("Press 0 to exit.\n");
        scanf("%d", &rain_amount);

        if (rain_amount == 0) {
            break;
        }

        simulate_rain(rain_amount);
        usleep(100000);
    }

    return 0;
}