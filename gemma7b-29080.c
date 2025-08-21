//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

char map[MAP_SIZE][MAP_SIZE] = {{
    '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-','-',
    '-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-','-',
    '-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-','-',
    '-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-','-',
    '-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-','-',
    '-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-','-',
    '-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-','-',
    '-', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', 'o', '-','-',
    '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-','-',
    '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-','-',
    '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-','-',
    '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-', '-', 'o', '-', '-','-'
}};

int main() {
    int x = 0, y = 0, direction = 1, food_eaten = 0, score = 0;
    char direction_char = ' ';

    system("clear");

    while (food_eaten < 10) {
        switch (direction) {
            case 1:
                y++;
                direction_char = 'N';
                break;
            case 2:
                x++;
                direction_char = 'E';
                break;
            case 3:
                y--;
                direction_char = 'S';
                break;
            case 4:
                x--;
                direction_char = 'W';
                break;
        }

        if (map[x][y] == 'o') {
            map[x][y] = '-';
            food_eaten++;
            score++;
        } else if (map[x][y] == '-') {
            direction = rand() % 4 + 1;
            direction_char = ' ';
        }

        system("clear");
        draw_map();
        printf("Score: %d\n", score);
        printf("Direction: %c\n", direction_char);

        sleep(0.1);
    }

    system("clear");
    draw_map();
    printf("You win!");

    return 0;
}

void draw_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}