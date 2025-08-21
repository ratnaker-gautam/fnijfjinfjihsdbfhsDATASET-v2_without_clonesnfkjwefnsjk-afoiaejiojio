//Falcon2-11B DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <math.h>

struct Point {
    double x;
    double y;
    double z;
};

struct Line {
    struct Point origin;
    struct Point direction;
};

struct Line intersection(struct Line line1, struct Line line2) {
    struct Line result;
    double x, y, z;

    x = (line1.origin.x - line2.origin.x) * (line2.direction.z - line1.direction.z) -
         (line1.origin.y - line2.origin.y) * (line2.direction.x - line1.direction.x);
    y = (line1.origin.x - line2.origin.x) * (line1.direction.z - line2.direction.z) -
         (line1.origin.z - line2.origin.z) * (line1.direction.x - line2.direction.x);
    z = (line1.origin.y - line2.origin.y) * (line1.direction.z - line2.direction.z) -
         (line1.origin.z - line2.origin.z) * (line1.direction.y - line2.direction.y);

    result.origin.x = line1.origin.x + (x / (line1.direction.z - line2.direction.z));
    result.origin.y = line1.origin.y + (y / (line1.direction.y - line2.direction.y));
    result.origin.z = line1.origin.z + (z / (line1.direction.x - line2.direction.x));
    result.direction.x = line1.direction.x - (x / (line1.direction.z - line2.direction.z));
    result.direction.y = line1.direction.y - (y / (line1.direction.y - line2.direction.y));
    result.direction.z = line1.direction.z - (z / (line1.direction.x - line2.direction.x));

    return result;
}

int main() {
    struct Line line1;
    line1.origin.x = 0;
    line1.origin.y = 0;
    line1.origin.z = 0;
    line1.direction.x = 1;
    line1.direction.y = 0;
    line1.direction.z = 0;

    struct Line line2;
    line2.origin.x = 1;
    line2.origin.y = 0;
    line2.origin.z = 0;
    line2.direction.x = 0;
    line2.direction.y = 1;
    line2.direction.z = 0;

    struct Line intersectionLine = intersection(line1, line2);

    printf("Intersection Point: (%f, %f, %f)\n", intersectionLine.origin.x,
           intersectionLine.origin.y, intersectionLine.origin.z);

    return 0;
}