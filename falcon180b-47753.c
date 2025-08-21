//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_ROADS 5
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define MAX_TIME 10
#define MIN_TIME 2

typedef struct {
    char name[20];
    int light;
    int time;
} Road;

Road roads[MAX_ROADS] = {{"Road 1", RED_LIGHT, 0}, {"Road 2", RED_LIGHT, 0}, {"Road 3", RED_LIGHT, 0}, {"Road 4", RED_LIGHT, 0}, {"Road 5", RED_LIGHT, 0}};

void change_light(int road_index, int new_light) {
    printf("Changing light for road %s to %d\n", roads[road_index].name, new_light);
    roads[road_index].light = new_light;
}

void update_time(int road_index) {
    roads[road_index].time++;
    if (roads[road_index].time >= MAX_TIME) {
        roads[road_index].time = MIN_TIME;
    }
}

void next_road() {
    int i;
    for (i = 0; i < MAX_ROADS; i++) {
        if (roads[i].light == RED_LIGHT) {
            printf("Switching to road %s\n", roads[i].name);
            change_light(i, GREEN_LIGHT);
            update_time(i);
            break;
        }
    }
}

int main() {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_ROADS; i++) {
        roads[i].light = RED_LIGHT;
        roads[i].time = rand() % MAX_TIME + MIN_TIME;
    }
    while (1) {
        for (i = 0; i < MAX_ROADS; i++) {
            printf("Road %d: ", i + 1);
            switch (roads[i].light) {
                case RED_LIGHT:
                    printf("Red light\n");
                    break;
                case YELLOW_LIGHT:
                    printf("Yellow light\n");
                    break;
                case GREEN_LIGHT:
                    printf("Green light\n");
                    break;
            }
        }
        next_road();
        sleep(1);
    }
    return 0;
}