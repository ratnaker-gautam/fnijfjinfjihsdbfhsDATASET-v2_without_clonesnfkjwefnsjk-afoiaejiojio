//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 10
#define MAX_RAIN_DROPS 1000
#define DROPS_PER_CLOUD 50
#define CLOUD_SPEED 2

void init_clouds();
void move_clouds();
void generate_rain();
void print_weather();

int main() {
    srand(time(NULL));
    init_clouds();

    while (1) {
        move_clouds();
        generate_rain();
        print_weather();
        usleep(100000);
    }

    return 0;
}

typedef struct {
    int x, y;
    int rain_drops;
} Cloud;

Cloud clouds[MAX_CLOUDS];
int num_clouds = 0;

void init_clouds() {
    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % 80 + 1;
        clouds[i].y = rand() % 24 + 1;
        clouds[i].rain_drops = 0;
    }

    num_clouds = rand() % MAX_CLOUDS + 1;

    for (int i = 0; i < num_clouds; i++) {
        clouds[i].rain_drops = DROPS_PER_CLOUD;
    }
}

void move_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        clouds[i].y++;

        if (clouds[i].y > 24) {
            clouds[i].y = 1;
            clouds[i].x = rand() % 80 + 1;
        }
    }
}

void generate_rain() {
    for (int i = 0; i < num_clouds; i++) {
        if (clouds[i].rain_drops > 0) {
            clouds[i].rain_drops--;

            int drop_x = clouds[i].x;
            int drop_y = clouds[i].y;

            while (drop_y < 24) {
                printf("*");
                drop_y++;
            }
        }
    }
}

void print_weather() {
    printf("\n");

    for (int i = 0; i < num_clouds; i++) {
        printf(" %c ", 219);
    }
}