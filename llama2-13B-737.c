//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 100000
#define M 1000

struct point {
    int x;
    int y;
};

struct line {
    struct point start;
    struct point end;
};

struct rectangle {
    struct point top_left;
    struct point bottom_right;
};

void init_arrays(int arr[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            arr[i][j] = (i * j) % 100;
        }
    }
}

void add_point(struct point *points, int num_points, struct point new_point) {
    for (int i = 0; i < num_points; i++) {
        if (points[i].x < new_point.x) {
            points[i].x = new_point.x;
            points[i].y = new_point.y;
        }
    }
    num_points++;
}

void add_line(struct line *lines, int num_lines, struct line new_line) {
    for (int i = 0; i < num_lines; i++) {
        if (lines[i].start.x < new_line.start.x) {
            lines[i].start.x = new_line.start.x;
            lines[i].start.y = new_line.start.y;
        }
        if (lines[i].end.x < new_line.end.x) {
            lines[i].end.x = new_line.end.x;
            lines[i].end.y = new_line.end.y;
        }
    }
    num_lines++;
}

void add_rectangle(struct rectangle *rectangles, int num_rectangles, struct rectangle new_rectangle) {
    for (int i = 0; i < num_rectangles; i++) {
        if (rectangles[i].top_left.x < new_rectangle.top_left.x) {
            rectangles[i].top_left.x = new_rectangle.top_left.x;
            rectangles[i].top_left.y = new_rectangle.top_left.y;
        }
        if (rectangles[i].bottom_right.x < new_rectangle.bottom_right.x) {
            rectangles[i].bottom_right.x = new_rectangle.bottom_right.x;
            rectangles[i].bottom_right.y = new_rectangle.bottom_right.y;
        }
    }
    num_rectangles++;
}

void print_arrays(int arr[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

void print_lines(struct line *lines, int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d: (%d, %d) -> (%d, %d)\n", i, lines[i].start.x, lines[i].start.y, lines[i].end.x, lines[i].end.y);
    }
}

void print_rectangles(struct rectangle *rectangles, int num_rectangles) {
    for (int i = 0; i < num_rectangles; i++) {
        printf("Rectangle %d: (%d, %d) -> (%d, %d)\n", i, rectangles[i].top_left.x, rectangles[i].top_left.y, rectangles[i].bottom_right.x, rectangles[i].bottom_right.y);
    }
}

int main() {
    int arr[N][M];
    struct line lines[M];
    struct rectangle rectangles[N];

    srand(time(NULL));

    init_arrays(arr);
    for (int i = 0; i < M; i++) {
        struct point new_point = {rand() % 10, rand() % 10};
        add_point(arr, N, new_point);
    }

    for (int i = 0; i < M; i++) {
        struct line new_line = {
            {rand() % 10, rand() % 10},
            {rand() % 10, rand() % 10}
        };
        add_line(lines, M, new_line);
    }

    for (int i = 0; i < N; i++) {
        struct rectangle new_rectangle = {
            {rand() % 10, rand() % 10},
            {rand() % 10, rand() % 10}
        };
        add_rectangle(rectangles, N, new_rectangle);
    }

    print_arrays(arr);
    print_lines(lines, M);
    print_rectangles(rectangles, N);

    return 0;
}