//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159
#define MAX_POLYGONS 100

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point vertices[MAX_POLYGONS];
    int vertexCount;
} Polygon;

typedef struct {
    float radius;
    Point center;
} Circle;

typedef struct {
    Polygon polygons[MAX_POLYGONS];
    Circle circles[MAX_POLYGONS];
    int polygonCount;
    int circleCount;
} GeometricWorld;

void initGeometricWorld(GeometricWorld *world) {
    world->polygonCount = 0;
    world->circleCount = 0;
}

void addPolygon(GeometricWorld *world, Point *vertices, int vertexCount) {
    if (world->polygonCount < MAX_POLYGONS) {
        for (int i = 0; i < vertexCount; i++) {
            world->polygons[world->polygonCount].vertices[i] = vertices[i];
        }
        world->polygons[world->polygonCount].vertexCount = vertexCount;
        world->polygonCount++;
    } else {
        printf("Maximum number of polygons reached.\n");
    }
}

void addCircle(GeometricWorld *world, Circle circle) {
    if (world->circleCount < MAX_POLYGONS) {
        world->circles[world->circleCount] = circle;
        world->circleCount++;
    } else {
        printf("Maximum number of circles reached.\n");
    }
}

float calculatePolygonArea(Polygon polygon) {
    float area = 0.0;
    for (int i = 0; i < polygon.vertexCount; i++) {
        int j = (i + 1) % polygon.vertexCount;
        area += (polygon.vertices[i].x * polygon.vertices[j].y) - (polygon.vertices[j].x * polygon.vertices[i].y);
    }
    return fabs(area) / 2.0;
}

float calculateCircleArea(Circle circle) {
    return PI * circle.radius * circle.radius;
}

void displayGeometry(GeometricWorld *world) {
    for (int i = 0; i < world->polygonCount; i++) {
        printf("Polygon %d: Area = %.2f\n", i + 1, calculatePolygonArea(world->polygons[i]));
    }
    
    for (int i = 0; i < world->circleCount; i++) {
        printf("Circle %d: Area = %.2f\n", i + 1, calculateCircleArea(world->circles[i]));
    }
}

Point createPoint(float x, float y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Circle createCircle(float radius, Point center) {
    Circle c;
    c.radius = radius;
    c.center = center;
    return c;
}

void generateRandomPolygon(GeometricWorld *world, int vertexCount) {
    Point vertices[MAX_POLYGONS];
    for (int i = 0; i < vertexCount; i++) {
        vertices[i] = createPoint(rand() % 100, rand() % 100);
    }
    addPolygon(world, vertices, vertexCount);
}

void generateRandomCircle(GeometricWorld *world) {
    float radius = rand() % 50 + 1; // Radius between 1 and 50
    Point center = createPoint(rand() % 100, rand() % 100);
    Circle circle = createCircle(radius, center);
    addCircle(world, circle);
}

int main() {
    srand(time(NULL));
    GeometricWorld world;
    initGeometricWorld(&world);

    // Generating random shapes
    for (int i = 0; i < 5; i++) {
        generateRandomPolygon(&world, rand() % 4 + 3); // Random polygons with 3 to 6 vertices
        generateRandomCircle(&world);
    }

    // Displaying area of geometric figures
    displayGeometry(&world);

    return 0;
}