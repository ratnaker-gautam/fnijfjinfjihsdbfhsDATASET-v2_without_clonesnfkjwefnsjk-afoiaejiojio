//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN_LEVEL 10

enum {
    SUNNY = 0,
    CLOUDY = 1,
    RAINY = 2
};

enum {
    N = 0,
    NE = 1,
    E = 2,
    SE = 3,
    S = 4,
    SW = 5,
    W = 6,
    NW = 7
};

struct cell {
    int weather;
    int rain_level;
};

int main() {
    srand(time(NULL));

    struct cell weather_map[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather_map[i][j].weather = SUNNY;
            weather_map[i][j].rain_level = 0;
        }
    }

    for (int i = 0; i < 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int direction = rand() % 8;
        int speed = rand() % 3 + 1;

        switch (direction) {
            case N:
                y--;
                break;
            case NE:
                x++;
                y--;
                break;
            case E:
                x++;
                break;
            case SE:
                x++;
                y++;
                break;
            case S:
                y++;
                break;
            case SW:
                x--;
                y++;
                break;
            case W:
                x--;
                break;
            case NW:
                x--;
                y--;
                break;
        }

        while (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            weather_map[y][x].weather = (weather_map[y][x].weather + 1) % 3;
            weather_map[y][x].rain_level = (weather_map[y][x].rain_level + 1) % MAX_RAIN_LEVEL;

            if (weather_map[y][x].rain_level > MAX_RAIN_LEVEL / 2) {
                weather_map[y][x].weather = RAINY;
            }

            x += speed;
            y += speed;
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (weather_map[i][j].weather) {
                case SUNNY:
                    printf(". ");
                    break;
                case CLOUDY:
                    printf(" : ");
                    break;
                case RAINY:
                    printf(" * ");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}