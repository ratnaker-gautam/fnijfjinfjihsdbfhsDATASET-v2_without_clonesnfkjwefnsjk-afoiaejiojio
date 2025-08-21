//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void draw_line(int x1, int y1, int x2, int y2) {
    int x = x1;
    int y = y1;
    while (x < x2) {
        printf(" ");
        x++;
    }
    while (y < y2) {
        printf(" ");
        y++;
    }
    printf("*");
}

int main() {
    int ball_x = 100;
    int ball_y = 100;
    int wall_x = 0;
    int wall_y = 0;
    int ball_speed_x = 2;
    int ball_speed_y = 2;

    while (1) {
        draw_line(wall_x, wall_y, wall_x + 100, wall_y);
        draw_line(wall_x, wall_y + 100, wall_x + 100, wall_y + 100);
        draw_line(wall_x, wall_y + 200, wall_x + 100, wall_y + 200);
        draw_line(wall_x + 200, wall_y, wall_x + 200, wall_y + 100);
        draw_line(wall_x + 200, wall_y + 100, wall_x + 200, wall_y + 200);
        draw_line(wall_x + 300, wall_y, wall_x + 300, wall_y + 100);
        draw_line(wall_x + 300, wall_y + 100, wall_x + 300, wall_y + 200);
        draw_line(wall_x + 400, wall_y, wall_x + 400, wall_y + 100);
        draw_line(wall_x + 400, wall_y + 100, wall_x + 400, wall_y + 200);
        draw_line(wall_x + 500, wall_y, wall_x + 500, wall_y + 100);
        draw_line(wall_x + 500, wall_y + 100, wall_x + 500, wall_y + 200);

        draw_line(wall_x, wall_y + 100, wall_x + 100, wall_y + 100);
        draw_line(wall_x, wall_y + 200, wall_x + 100, wall_y + 200);
        draw_line(wall_x + 200, wall_y + 100, wall_x + 200, wall_y + 200);
        draw_line(wall_x + 300, wall_y + 100, wall_x + 300, wall_y + 200);
        draw_line(wall_x + 400, wall_y + 100, wall_x + 400, wall_y + 200);
        draw_line(wall_x + 500, wall_y + 100, wall_x + 500, wall_y + 200);

        draw_line(wall_x + 100, wall_y, wall_x + 200, wall_y);
        draw_line(wall_x + 200, wall_y, wall_x + 300, wall_y);
        draw_line(wall_x + 300, wall_y, wall_x + 400, wall_y);
        draw_line(wall_x + 400, wall_y, wall_x + 500, wall_y);

        draw_line(wall_x + 100, wall_y + 100, wall_x + 200, wall_y + 100);
        draw_line(wall_x + 200, wall_y + 100, wall_x + 300, wall_y + 100);
        draw_line(wall_x + 300, wall_y + 100, wall_x + 400, wall_y + 100);
        draw_line(wall_x + 400, wall_y + 100, wall_x + 500, wall_y + 100);

        draw_line(wall_x + 100, wall_y + 200, wall_x + 200, wall_y + 200);
        draw_line(wall_x + 200, wall_y + 200, wall_x + 300, wall_y + 200);
        draw_line(wall_x + 300, wall_y + 200, wall_x + 400, wall_y + 200);
        draw_line(wall_x + 400, wall_y + 200, wall_x + 500, wall_y + 200);

        draw_line(wall_x + 100, wall_y + 300, wall_x + 200, wall_y + 300);
        draw_line(wall_x + 200, wall_y + 300, wall_x + 300, wall_y + 300);
        draw_line(wall_x + 300, wall_y + 300, wall_x + 400, wall_y + 300);
        draw_line(wall_x + 400, wall_y + 300, wall_x + 500, wall_y + 300);

        draw_line(wall_x + 100, wall_y + 400, wall_x + 200, wall_y + 400);
        draw_line(wall_x + 200, wall_y + 400, wall_x + 300, wall_y + 400);
        draw_line(wall_x + 300, wall_y + 400, wall_x + 400, wall_y + 400);
        draw_line(wall_x + 400, wall_y + 400, wall_x + 500, wall_y + 400);

        draw_line(wall_x + 100, wall_y + 500, wall_x + 200, wall_y + 500);
        draw_line(wall_x + 200, wall_y + 500, wall_x + 300, wall_y + 500);
        draw_line(wall_x + 300, wall_y + 500, wall_x + 400, wall_y + 500);
        draw_line(wall_x + 400, wall_y + 500, wall_x + 500, wall_y + 500);

        draw_line(ball_x, ball_y, ball_x + ball_speed_x, ball_y + ball_speed_y);

        if (ball_x < 0 || ball_x > 600 || ball_y < 0 || ball_y > 600) {
            ball_x = 100;
            ball_y = 100;
            ball_speed_x = 2;
            ball_speed_y = 2;
        }

        if (ball_y == 0 && ball_x == 100) {
            printf("You win!");
            break;
        }

        sleep(1);
    }
    return 0;
}