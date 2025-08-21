//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

typedef struct {
    Point center;
    Point focus1;
    Point focus2;
    double majorAxis;
    double minorAxis;
} Ellipse;

typedef struct {
    Point center;
    double a;
    double b;
    double c;
} Hyperbola;

typedef enum {
    POINT,
    LINE,
    CIRCLE,
    ELLIPSE,
    HYPERBOLA
} ShapeType;

typedef struct {
    ShapeType type;
    union {
        Point point;
        Line line;
        Circle circle;
        Ellipse ellipse;
        Hyperbola hyperbola;
    } shape;
} Shape;

int main() {
    Shape shape;
    shape.type = POINT;
    shape.shape.point.x = 0;
    shape.shape.point.y = 0;

    printf("Shape type: %d\n", shape.type);
    printf("Shape coordinates: (%d, %d)\n", shape.shape.point.x, shape.shape.point.y);

    return 0;
}