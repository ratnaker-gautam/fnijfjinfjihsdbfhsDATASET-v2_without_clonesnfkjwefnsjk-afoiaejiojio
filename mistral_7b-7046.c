//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>

typedef struct { float x, y; } Point;
typedef struct { Point p; int recurse; } Node;

const Point origin = { 0.0f, 0.0f };
const float scale = 0.7f;
const float juliaSetParamX = 0.3f;
const float juliaSetParamY = 0.3f;
const float maxIterations = 1000.0f;
const float minDistToRecurse = 0.01f;
const float threshold = 2.0f;

float magnitude(Point p) {
    return sqrtf(p.x * p.x + p.y * p.y);
}

Point add(Point a, Point b) {
    Point result = { a.x + b.x, a.y + b.y };
    return result;
}

Point multiply(Point a, float b) {
    Point result = { a.x * b, a.y * b };
    return result;
}

Node* recurse(Point p) {
    Node* node = (Node*)calloc(1, sizeof(Node));
    node->p = p;
    node->recurse = 0;

    float zx = p.x;
    float zy = p.y;
    float z = 0.0f;

    for (float i = 0.0f; i < maxIterations; i++) {
        z = z * z + cabsf(0.7f * (zx * zx - zy * zy) + juliaSetParamX) + juliaSetParamY;
        if (z > threshold) {
            node->recurse = (int)i;
            break;
        }
        zx = zx * z * (3.0f - 2.0f * fabsf(zx)) + p.x;
        zy = zy * z * (3.0f - 2.0f * fabsf(zy)) + p.y;
    }

    return node;
}

void plotPoint(float x, float y) {
    Point p = { x, y };
    Node* node = recurse(p);

    if (node->recurse == 0) {
        printf("\033[%d;%dH%c", (int)(20.0f + node->p.y * 20.0f), (int)(50.0f + node->p.x * 20.0f), node->recurse > 500 ? '.' : ' ');
        free(node);
    }
}

void generateFractal(float xMin, float xMax, float yMin, float yMax) {
    srand(time(NULL));

    for (float y = yMin; y < yMax; y += 0.02f) {
        for (float x = xMin; x < xMax; x += 0.02f) {
            plotPoint(x, y);
        }
    }
}

int main() {
    float xMin = origin.x - 1.5f;
    float xMax = origin.x + 1.5f;
    float yMin = origin.y - 1.5f;
    float yMax = origin.y + 1.5f;

    generateFractal(xMin, xMax, yMin, yMax);

    return EXIT_SUCCESS;
}