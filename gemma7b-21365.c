//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: shape shifting
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct Shape {
    int x, y;
    char type;
} Shape;

Shape shapes[MAX_SIZE];

void initShapes() {
    for (int i = 0; i < MAX_SIZE; i++) {
        shapes[i].x = -1;
        shapes[i].y = -1;
        shapes[i].type = '\0';
    }
}

void generateShapes() {
    for (int i = 0; i < MAX_SIZE; i++) {
        shapes[i].x = rand() % MAX_SIZE;
        shapes[i].y = rand() % MAX_SIZE;
        shapes[i].type = 'a' + rand() % 3;
    }
}

void drawShapes() {
    for (int i = 0; i < MAX_SIZE; i++) {
        switch (shapes[i].type) {
            case 'a':
                printf("O ");
                break;
            case 'b':
                printf("X ");
                break;
            case 'c':
                printf("* ");
                break;
        }
    }
    printf("\n");
}

int main() {
    initShapes();
    generateShapes();
    drawShapes();

    return 0;
}