//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_RAINDROPS 1000

typedef struct {
    int x, y;
    char shape;
} raindrop_t;

void init_screen(void) {
    system("clear");
    printf("+--------+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("-----+");
    }
    printf("----+\n");
}

void draw_raindrop(raindrop_t drop) {
    printf("%c", 219);
}

void simulate_weather(int duration) {
    srand(time(NULL));
    init_screen();

    raindrop_t raindrops[MAX_RAINDROPS];
    int num_raindrops = 0;

    for (int i = 0; i < duration; i++) {
        if (num_raindrops >= MAX_RAINDROPS) {
            printf("\nToo many raindrops! Exiting...\n");
            exit(1);
        }

        int x = rand() % WIDTH;
        int y = 0;

        while (y < HEIGHT && raindrops[y].y!= -1) {
            y++;
        }

        if (y == HEIGHT) {
            printf("\nNo more space for raindrops! Exiting...\n");
            exit(1);
        }

        raindrops[y].x = x;
        raindrops[y].y = 0;
        raindrops[y].shape = 219;
        num_raindrops++;

        for (int j = 0; j < y; j++) {
            raindrops[j].y++;
            raindrops[j].shape = 32;
        }

        draw_screen(raindrops, num_raindrops);
        usleep(100000);
    }
}

void draw_screen(raindrop_t drops[], int num_drops) {
    init_screen();

    for (int i = 0; i < num_drops; i++) {
        draw_raindrop(drops[i]);
    }

    printf("\n");
}

int main(void) {
    int duration;

    printf("Enter the duration of the simulation in seconds: ");
    scanf("%d", &duration);

    simulate_weather(duration);

    return 0;
}