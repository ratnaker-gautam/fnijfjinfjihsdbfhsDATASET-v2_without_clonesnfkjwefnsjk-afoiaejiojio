//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_LINE 1000
#define PI 3.14159

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point start, end;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

typedef struct {
    Point top_left, bottom_right;
} Rectangle;

void draw_point(FILE *file, Point point) {
    fprintf(file, "%.2f,%.2f->", point.x, point.y);
}

void draw_line(FILE *file, Line line) {
    fprintf(file, "Line: ");
    draw_point(file, line.start);
    draw_point(file, line.end);
}

void draw_circle(FILE *file, Circle circle) {
    fprintf(file, "Circle: ");
    draw_point(file, circle.center);
    fprintf(file, "R=%.2f", circle.radius);
}

void draw_rectangle(FILE *file, Rectangle rectangle) {
    fprintf(file, "Rectangle: ");
    draw_point(file, rectangle.top_left);
    draw_point(file, rectangle.bottom_right);
}

int main() {
    FILE *file = fopen("image.txt", "w");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    Point points[MAX_SIZE];
    int num_points = 0;
    while (1) {
        char input[MAX_LINE];
        printf("Enter command: ");
        fgets(input, MAX_LINE, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "point") == 0) {
            Point point;
            sscanf(input, " %c %d,%d", &point.x, &point.y);
            draw_point(file, point);
            points[num_points++] = point;
        } else if (strcmp(input, "line") == 0) {
            Point start, end;
            sscanf(input, " %c %d,%d %d,%d", &start.x, &start.y, &end.x, &end.y);
            draw_line(file, (Line){start, end});
        } else if (strcmp(input, "circle") == 0) {
            Circle circle;
            sscanf(input, " %c %d,%d %d", &circle.center.x, &circle.center.y, &circle.radius);
            draw_circle(file, circle);
        } else if (strcmp(input, "rectangle") == 0) {
            Rectangle rectangle;
            sscanf(input, " %c %d,%d %d,%d", &rectangle.top_left.x, &rectangle.top_left.y, &rectangle.bottom_right.x, &rectangle.bottom_right.y);
            draw_rectangle(file, rectangle);
        } else {
            printf("Invalid command\n");
        }
    }
    fclose(file);
    return 0;
}