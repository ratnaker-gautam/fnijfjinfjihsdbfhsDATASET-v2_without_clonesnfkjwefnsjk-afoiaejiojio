//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

#define MAX_ROAD_SIZE 10
#define MAX_ROAD_COUNT 3

typedef struct {
    int id;
    int road_size;
    int road_count;
    int road_status[MAX_ROAD_COUNT];
} Road;

void init_road(Road *road, int id, int road_size, int road_count) {
    road->id = id;
    road->road_size = road_size;
    road->road_count = road_count;
    for (int i = 0; i < road_count; i++) {
        road->road_status[i] = RED;
    }
}

void update_road_status(Road *road, int road_id, int road_status) {
    road->road_status[road_id] = road_status;
}

int get_road_status(Road *road, int road_id) {
    return road->road_status[road_id];
}

void print_road_status(Road *road) {
    for (int i = 0; i < road->road_count; i++) {
        printf("[%d] ", road->road_status[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // Initialize roads
    Road road1 = {1, 4, 2, {RED, RED}};
    Road road2 = {2, 4, 2, {RED, RED}};
    Road road3 = {3, 4, 2, {RED, RED}};
    init_road(&road1, 1, 4, 2);
    init_road(&road2, 2, 4, 2);
    init_road(&road3, 3, 4, 2);

    // Main loop
    while (1) {
        // Print road status
        printf("Road 1: ");
        print_road_status(&road1);
        printf("Road 2: ");
        print_road_status(&road2);
        printf("Road 3: ");
        print_road_status(&road3);

        // Change road status
        int road_id = rand() % 3;
        int road_status = rand() % 3;
        update_road_status(&road1, road_id, road_status);
        update_road_status(&road2, road_id, road_status);
        update_road_status(&road3, road_id, road_status);

        // Wait for 1 second
        sleep(1);
    }

    return 0;
}