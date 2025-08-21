//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void draw_ball(int *balls, int ball_count);
void print_balls(int *balls, int ball_count);
void print_bingo(int *balls, int ball_count);

int main(void)
{
    int ball_count = 15;
    int balls[ball_count];
    int num_drawn = 0;
    int num_win = 0;

    srand(time(NULL));

    for (int i = 0; i < ball_count; i++) {
        balls[i] = rand() % 75 + 1;
    }

    while (num_drawn < ball_count) {
        draw_ball(balls, ball_count);
        num_drawn++;
    }

    print_balls(balls, ball_count);

    for (int i = 0; i < ball_count; i++) {
        if (num_drawn == ball_count &&!bingo_check(balls, ball_count)) {
            continue;
        }
        num_win++;
        print_bingo(balls, ball_count);
    }

    printf("\n%d - BINGO!\n", num_win);
    return 0;
}

void draw_ball(int *balls, int ball_count)
{
    int ball = rand() % ball_count + 1;
    balls[ball - 1]++;
}

void print_balls(int *balls, int ball_count)
{
    printf("\nBalls drawn so far:\n");
    for (int i = 0; i < ball_count; i++) {
        printf("%d ", balls[i]);
    }
    printf("\n");
}

void print_bingo(int *balls, int ball_count)
{
    printf("BINGO!\n");
    for (int i = 0; i < ball_count; i++) {
        printf("%d ", balls[i]);
    }
    printf("\n");
}

int bingo_check(int *balls, int ball_count)
{
    int i;
    int count = 0;

    for (i = 0; i < ball_count; i++) {
        if (balls[i] == 5) {
            count++;
        }
    }

    if (count == 5) {
        return 1;
    }

    return 0;
}