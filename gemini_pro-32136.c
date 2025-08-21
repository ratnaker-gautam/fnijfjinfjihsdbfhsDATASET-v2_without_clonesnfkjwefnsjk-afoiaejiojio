//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct car {
    int id;
    int speed;
    int lane;
    struct car *next;
} car;

typedef struct road {
    int num_lanes;
    struct car *head[10];
    struct car *tail[10];
} road;

void init_road(road *r, int num_lanes) {
    r->num_lanes = num_lanes;
    for (int i = 0; i < num_lanes; i++) {
        r->head[i] = NULL;
        r->tail[i] = NULL;
    }
}

void add_car(road *r, int lane, int speed) {
    struct car *new_car = malloc(sizeof(struct car));
    new_car->id = rand() % 1000;
    new_car->speed = speed;
    new_car->lane = lane;
    new_car->next = NULL;

    if (r->head[lane] == NULL) {
        r->head[lane] = new_car;
        r->tail[lane] = new_car;
    } else {
        r->tail[lane]->next = new_car;
        r->tail[lane] = new_car;
    }
}

void move_cars(road *r) {
    for (int i = 0; i < r->num_lanes; i++) {
        struct car *current_car = r->head[i];
        while (current_car != NULL) {
            if (current_car->speed > 0) {
                current_car->speed--;
                if (current_car->speed == 0) {
                    remove_car(r, i, current_car->id);
                }
            }
            current_car = current_car->next;
        }
    }
}

void remove_car(road *r, int lane, int id) {
    struct car *current_car = r->head[lane];
    struct car *previous_car = NULL;

    while (current_car != NULL && current_car->id != id) {
        previous_car = current_car;
        current_car = current_car->next;
    }

    if (current_car == NULL) {
        return;
    }

    if (current_car == r->head[lane]) {
        r->head[lane] = current_car->next;
    } else {
        previous_car->next = current_car->next;
    }

    if (current_car == r->tail[lane]) {
        r->tail[lane] = previous_car;
    }

    free(current_car);
}

void print_road(road *r) {
    for (int i = 0; i < r->num_lanes; i++) {
        struct car *current_car = r->head[i];
        printf("Lane %d: ", i + 1);
        while (current_car != NULL) {
            printf("%d ", current_car->id);
            current_car = current_car->next;
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    road r;
    init_road(&r, 3);

    for (int i = 0; i < 10; i++) {
        add_car(&r, rand() % 3, rand() % 10);
    }

    print_road(&r);

    for (int i = 0; i < 10; i++) {
        move_cars(&r);
        print_road(&r);
    }

    return 0;
}