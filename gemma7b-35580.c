//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
    int x, y, direction, speed, lane;
    struct Car* next;
} Car;

void move_cars(Car* head) {
    Car* current = head;
    while (current) {
        switch (current->direction) {
            case 0:
                current->x++;
                break;
            case 1:
                current->y++;
                break;
            case 2:
                current->x--;
                break;
            case 3:
                current->y--;
                break;
        }
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    Car* head = NULL;
    for (int i = 0; i < MAX_CARS; i++) {
        head = insert_car(head);
    }

    move_cars(head);

    return 0;
}

void insert_car(Car* head) {
    Car* new_car = malloc(sizeof(Car));
    new_car->x = rand() % 10;
    new_car->y = rand() % 10;
    new_car->direction = rand() % 4;
    new_car->speed = rand() % 5;
    new_car->lane = rand() % 3;
    new_car->next = head;
    head = new_car;
    return head;
}