//Gemma-7B DATASET v1.0 Category: Table Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_SHAPE_CHANGE 5

typedef struct Shape
{
    int shape_type;
    int x;
    int y;
} Shape;

Shape change_shape(Shape shape)
{
    int rand_shape = rand() % MAX_SHAPE_CHANGE;
    switch (rand_shape)
    {
        case 0:
            shape.shape_type = 0;
            shape.x = rand() % 10;
            shape.y = rand() % 10;
            break;
        case 1:
            shape.shape_type = 1;
            shape.x = rand() % 10;
            shape.y = rand() % 10;
            break;
        case 2:
            shape.shape_type = 2;
            shape.x = rand() % 10;
            shape.y = rand() % 10;
            break;
        case 3:
            shape.shape_type = 3;
            shape.x = rand() % 10;
            shape.y = rand() % 10;
            break;
        case 4:
            shape.shape_type = 4;
            shape.x = rand() % 10;
            shape.y = rand() % 10;
            break;
    }

    return shape;
}

int main()
{
    Shape shape;
    shape.shape_type = 0;
    shape.x = 5;
    shape.y = 5;

    for (int i = 0; i < 10; i++)
    {
        shape = change_shape(shape);
        switch (shape.shape_type)
        {
            case 0:
                printf("Circle at (%d, %d)\n", shape.x, shape.y);
                break;
            case 1:
                printf("Square at (%d, %d)\n", shape.x, shape.y);
                break;
            case 2:
                printf("Triangle at (%d, %d)\n", shape.x, shape.y);
                break;
            case 3:
                printf("Rectangle at (%d, %d)\n", shape.x, shape.y);
                break;
            case 4:
                printf("Hexagon at (%d, %d)\n", shape.x, shape.y);
                break;
        }
    }

    return 0;
}