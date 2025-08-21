//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y, z;
} Point3D;

double VectorLength(Point3D v) {
    return sqrt(pow(v.x, 2) + pow(v.y, 2) + pow(v.z, 2));
}

Point3D VectorAdd(Point3D a, Point3D b) {
    Point3D result;

    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

Point3D ScaleVector(Point3D v, double s) {
    Point3D result;

    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;

    return result;
}

Point3D SubtractPointFromPoint(Point3D a, Point3D b) {
    Point3D result;

    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}

Point3D DotProduct(Point3D a, Point3D b) {
    return (Point3D){a.x * b.x + a.y * b.y + a.z * b.z};
}

void PrintPoint(Point3D p) {
    printf("(%lf, %lf, %lf)", p.x, p.y, p.z);
}

int main() {
    Point3D p1 = {1.0, 2.0, 3.0};
    Point3D p2 = {4.0, 5.0, 6.0};
    Point3D diff;
    double dist;

    diff = SubtractPointFromPoint(p1, p2);
    dist = VectorLength(diff);

    printf("Point 1: ");
    PrintPoint(p1);
    printf(", Point 2: ");
    PrintPoint(p2);
    printf(", Distance between them: %.2lf\n", dist);

    Point3D v = {1.0, 2.0, 3.0};
    Point3D w = {1.0, 2.0, 1.0};
    Point3D u = DotProduct(v, w);
    Point3D product = ScaleVector(v, u.x);

    printf("Vector v: ");
    PrintPoint(v);
    printf(", Vector w: ");
    PrintPoint(w);
    printf(", Dot product: ");
    PrintPoint(u);
    printf(", Product of dot product and vector v: ");
    PrintPoint(product);

    return 0;
}