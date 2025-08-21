//Falcon2-11B DATASET v1.0 Category: Math exercise ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

struct shape {
    int x, y, width, height;
};

void print_shape(struct shape *shape) {
    printf("X = %d, Y = %d, Width = %d, Height = %d\n", shape->x, shape->y, shape->width, shape->height);
}

void change_shape(struct shape *shape) {
    shape->x += 10;
    shape->y += 10;
    shape->width += 5;
    shape->height += 5;
}

int main() {
    struct shape shape1;
    struct shape shape2;
    struct shape shape3;

    shape1.x = 50;
    shape1.y = 50;
    shape1.width = 100;
    shape1.height = 100;

    print_shape(&shape1);

    change_shape(&shape1);

    print_shape(&shape1);

    shape2 = shape1;

    print_shape(&shape2);

    change_shape(&shape2);

    print_shape(&shape2);

    shape3 = shape1;

    change_shape(&shape3);

    print_shape(&shape3);

    return 0;
}