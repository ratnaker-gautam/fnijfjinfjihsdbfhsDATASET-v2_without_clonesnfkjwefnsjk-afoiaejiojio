//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 100
#define CLOUD_SPEED 2
#define CLOUD_SIZE 5
#define RAIN_CHANCE 10
#define RAIN_DURATION 5
#define THUNDER_CHANCE 5
#define THUNDER_DURATION 3

typedef struct {
    int x, y;
    int speed;
    int size;
    int rain;
    int thunder;
    int duration;
} Cloud;

Cloud clouds[MAX_CLOUDS];
int num_clouds = 0;

void init_clouds() {
    srand(time(0));
    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % 80;
        clouds[i].y = rand() % 24;
        clouds[i].speed = CLOUD_SPEED;
        clouds[i].size = CLOUD_SIZE;
        clouds[i].rain = 0;
        clouds[i].thunder = 0;
        clouds[i].duration = 0;
    }
    num_clouds = rand() % MAX_CLOUDS + 1;
    for (int i = 0; i < num_clouds; i++) {
        int index = rand() % MAX_CLOUDS;
        clouds[index].rain = 1;
    }
}

void move_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        clouds[i].x -= clouds[i].speed;
        if (clouds[i].x < 0) {
            clouds[i].x = 80;
            clouds[i].y = rand() % 24;
        }
    }
}

void draw_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        if (clouds[i].rain) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void weather_report() {
    int sunny = 0;
    int cloudy = 0;
    int rainy = 0;
    int stormy = 0;

    for (int i = 0; i < num_clouds; i++) {
        if (clouds[i].rain) {
            rainy++;
        } else if (clouds[i].thunder) {
            stormy++;
        } else {
            cloudy++;
        }
    }

    if (rainy == num_clouds) {
        printf("It's a total downpour out there!\n");
    } else if (stormy == num_clouds) {
        printf("You might want to stay inside, it's a thunderstorm!\n");
    } else if (cloudy == num_clouds) {
        printf("It's a bit cloudy today.\n");
    } else {
        printf("The sun is shining brightly!\n");
    }
}

int main() {
    init_clouds();

    while (1) {
        move_clouds();
        draw_clouds();
        weather_report();
        sleep(1);
    }

    return 0;
}