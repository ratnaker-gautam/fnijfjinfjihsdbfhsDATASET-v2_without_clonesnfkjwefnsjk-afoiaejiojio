//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glu.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rectangle;

typedef struct {
    int red;
    int green;
    int blue;
} Color;

typedef struct {
    Rectangle bounds;
    Color fillColor;
} Shape;

Shape createShape(int x, int y, int width, int height, Color fillColor) {
    Shape shape;
    shape.bounds.x = x;
    shape.bounds.y = y;
    shape.bounds.width = width;
    shape.bounds.height = height;
    shape.fillColor = fillColor;
    return shape;
}

void drawShape(Shape shape) {
    glColor3f(shape.fillColor.red / 255.0, shape.fillColor.green / 255.0, shape.fillColor.blue / 255.0);
    glRectf(shape.bounds.x, shape.bounds.y, shape.bounds.width, shape.bounds.height);
}

void clear() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

int main() {
    glutInit();
    glutCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutDisplayFunc(drawShape);
    glutMouseFunc(createShape);
    glutMainLoop();
    return 0;
}