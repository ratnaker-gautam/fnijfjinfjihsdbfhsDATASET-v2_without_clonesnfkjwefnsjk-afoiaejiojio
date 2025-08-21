//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Point;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int color;
} Shape;

typedef struct {
    Point* points;
    int num_points;
} Polygon;

typedef struct {
    Shape* shapes;
    int num_shapes;
} House;

House createHouse() {
    House house;
    house.shapes = malloc(sizeof(Shape) * 5);
    house.num_shapes = 5;
    return house;
}

void drawShape(House* house, Shape* shape) {
    printf("Drawing shape %d at (%d, %d)\n", shape->color, shape->x, shape->y);
    for (int i = 0; i < shape->height; i++) {
        for (int j = 0; j < shape->width; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void drawHouse(House* house) {
    for (int i = 0; i < house->num_shapes; i++) {
        drawShape(house, house->shapes + i);
    }
}

int main() {
    House house = createHouse();

    Point* points[5] = {
        {10, 10, 20, 20},
        {30, 30, 10, 10},
        {50, 50, 20, 20},
        {70, 70, 30, 30},
        {90, 90, 40, 40}
    };

    Shape shapes[5] = {
        {10, 10, 20, 20, "red"},
        {30, 30, 10, 10, "green"},
        {50, 50, 20, 20, "blue"},
        {70, 70, 30, 30, "yellow"},
        {90, 90, 40, 40, "black"}
    };

    Polygon* polygons[5] = {
        {points, 5},
        {points, 5},
        {points, 5},
        {points, 5},
        {points, 5}
    };

    House* houses[5] = {
        &house,
        &house,
        &house,
        &house,
        &house
    };

    for (int i = 0; i < 5; i++) {
        houses[i]->shapes = shapes + i;
        houses[i]->num_shapes = 1;
        printf("House %d:\n", i + 1);
        drawHouse(houses[i]);
    }

    return 0;
}