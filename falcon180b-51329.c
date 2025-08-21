//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int WIDTH = 100;
const int HEIGHT = 50;
const int NUM_CELLS = WIDTH * HEIGHT;

int main() {
    srand(time(NULL));
    int weather_map[NUM_CELLS];
    for (int i = 0; i < NUM_CELLS; i++) {
        weather_map[i] = rand() % 2;
    }

    while (1) {
        for (int i = 0; i < NUM_CELLS; i++) {
            int left_neighbor = (i - 1) / WIDTH * HEIGHT + i - 1;
            int right_neighbor = (i + 1) / WIDTH * HEIGHT + i - 1;
            int top_neighbor = i / WIDTH * HEIGHT + i - 1;
            int bottom_neighbor = (i + 1) / WIDTH * HEIGHT + i - 1;

            int num_neighbors = 0;
            if (left_neighbor >= 0 && left_neighbor < NUM_CELLS && weather_map[left_neighbor] == 1) {
                num_neighbors++;
            }
            if (right_neighbor >= 0 && right_neighbor < NUM_CELLS && weather_map[right_neighbor] == 1) {
                num_neighbors++;
            }
            if (top_neighbor >= 0 && top_neighbor < NUM_CELLS && weather_map[top_neighbor] == 1) {
                num_neighbors++;
            }
            if (bottom_neighbor >= 0 && bottom_neighbor < NUM_CELLS && weather_map[bottom_neighbor] == 1) {
                num_neighbors++;
            }

            if (num_neighbors == 3) {
                weather_map[i] = 1;
            } else if (num_neighbors == 2) {
                if (rand() % 2 == 0) {
                    weather_map[i] = 1;
                }
            } else if (num_neighbors == 1) {
                if (rand() % 2 == 0) {
                    weather_map[i] = 1;
                }
            } else {
                weather_map[i] = 0;
            }
        }

        for (int i = 0; i < NUM_CELLS; i++) {
            printf("%d", weather_map[i]);
        }
        printf("\n");
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}