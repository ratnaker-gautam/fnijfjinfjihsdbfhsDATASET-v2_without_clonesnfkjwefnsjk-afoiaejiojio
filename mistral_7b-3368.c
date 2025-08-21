//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int x, y;
    char vehicleType;
} Vehicle;

typedef struct {
    int width, height;
    Vehicle **grid;
} City;

void initCity(City *city, int w, int h) {
    city->width = w;
    city->height = h;
    city->grid = malloc(sizeof(Vehicle*) * h);

    for (int i = 0; i < h; i++) {
        city->grid[i] = calloc(w, sizeof(Vehicle));
    }
}

void addVehicle(City *city, int x, int y, char vehicleType) {
    city->grid[y][x] = (Vehicle){.x = x, .y = y, .vehicleType = vehicleType};
}

void simulateTraffic(City *city) {
    srand(time(NULL));

    for (int i = 0; i < city->width * city->height; i++) {
        int x, y;
        x = rand() % city->width;
        y = rand() % city->height;

        if (city->grid[y][x].vehicleType == '\0') {
            city->grid[y][x] = (Vehicle){.x = x, .y = y, .vehicleType = 'C'};
            printf("Car added at (%d, %d)\n", x, y);
        }
    }

    for (int i = 0; i < city->height; i++) {
        for (int j = 0; j < city->width; j++) {
            if (city->grid[i][j].vehicleType != '\0') {
                int dx[4] = {-1, 0, 1, 0};
                int dy[4] = {0, 1, 0, -1};

                int moves = rand() % 4;
                int nx = city->grid[i][j].x + dx[moves];
                int ny = city->grid[i][j].y + dy[moves];

                if (nx >= 0 && nx < city->width && ny >= 0 && ny < city->height && city->grid[ny][nx].vehicleType == '\0') {
                    city->grid[i][j].x = nx;
                    city->grid[i][j].y = ny;
                    city->grid[ny][nx].vehicleType = city->grid[i][j].vehicleType;
                    city->grid[i][j].vehicleType = '\0';
                    printf("Car moved from (%d, %d) to (%d, %d)\n", city->grid[i][j].x, city->grid[i][j].y, nx, ny);
                }
            }
        }
    }
}

int main() {
    City myCity;
    initCity(&myCity, 10, 10);

    addVehicle(&myCity, 0, 0, 'B');
    addVehicle(&myCity, 5, 5, 'T');

    simulateTraffic(&myCity);

    for (int i = 0; i < myCity.height; i++) {
        for (int j = 0; j < myCity.width; j++) {
            if (myCity.grid[i][j].vehicleType != '\0') {
                printf("%c ", myCity.grid[i][j].vehicleType);
            } else {
                printf("._ ");
            }
        }
        printf("\n");
    }

    freeCity(&myCity);
    return 0;
}

void freeCity(City *city) {
    for (int i = 0; i < city->height; i++) {
        free(city->grid[i]);
    }
    free(city->grid);
    city->grid = NULL;
}