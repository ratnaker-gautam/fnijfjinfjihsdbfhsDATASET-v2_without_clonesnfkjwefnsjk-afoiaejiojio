//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT 10

struct road {
    int cars;
    int capacity;
};

void init_road(struct road *road) {
    road->cars = 0;
    road->capacity = rand() % 50 + 1;
}

void add_car(struct road *road) {
    if (road->cars >= road->capacity) {
        printf("Road is full, car has to wait\n");
        return;
    }

    road->cars++;
    printf("Car added to the road\n");
}

void remove_car(struct road *road) {
    if (road->cars == 0) {
        printf("There are no cars on the road\n");
        return;
    }

    road->cars--;
    printf("Car removed from the road\n");
}

int main() {
    srand(time(0));

    struct road roads[MAX_ROADS];

    for (int i = 0; i < MAX_ROADS; i++) {
        init_road(&roads[i]);
    }

    int choice;

    while (1) {
        printf("1. Add car\n2. Remove car\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int road_id;
            printf("Enter road ID: ");
            scanf("%d", &road_id);

            if (road_id >= MAX_ROADS) {
                printf("Invalid road ID\n");
                break;
            }

            add_car(&roads[road_id]);
            break;

        case 2:
            road_id = rand() % MAX_ROADS;

            if (roads[road_id].cars == 0) {
                printf("There are no cars on the road\n");
                break;
            }

            remove_car(&roads[road_id]);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}