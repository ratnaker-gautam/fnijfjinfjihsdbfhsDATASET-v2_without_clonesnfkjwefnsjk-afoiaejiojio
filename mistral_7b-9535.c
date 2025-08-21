//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: shape shifting
#define SHAPE_SHIFT

#ifdef SHAPE_SHIFT
#define SIZE 10
typedef struct {
    int x, y;
} point;

point shape[SIZE];

void init_square() {
    int i;
    for (i = 0; i < SIZE; i++) {
        shape[i].x = i;
        shape[i].y = i;
    }
}

void init_circle() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        j = SIZE - i - 1;
        shape[i].x = j;
        shape[i].y = i;
    }
}

void draw_square() {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (i % 2 == 0) {
            printf("*");
        } else {
            printf(" ");
        }
        printf("%d,%d\n", shape[i].x, shape[i].y);
    }
}

void draw_circle() {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%d,%d\n", shape[i].x, shape[i].y);
    }
}

#else
#define SIZE 5
typedef unsigned char byte;

byte matrix[SIZE][SIZE];

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            matrix[i][j] = i + j < SIZE ? 1 : 0;
        }
    }
}

void draw() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c", matrix[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}
#endif

int main() {
#ifdef SHAPE_SHIFT
    init_square();
    draw_square();
    init_circle();
    draw_circle();
#else
    init();
    draw();
#endif
    return 0;
}