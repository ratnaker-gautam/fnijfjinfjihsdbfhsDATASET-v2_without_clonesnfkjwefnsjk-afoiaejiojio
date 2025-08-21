//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int shape;
    int id;
} ShapeShifter;

void printShape(ShapeShifter ss) {
    switch(ss.shape) {
        case 1:
            printf("Square\n");
            break;
        case 2:
            printf("Circle\n");
            break;
        case 3:
            printf("Triangle\n");
            break;
        case 4:
            printf("Hexagon\n");
            break;
        default:
            printf("Unknown shape\n");
    }
}

void changeShape(ShapeShifter *ss, int newShape) {
    ss->shape = newShape;
}

int main() {
    ShapeShifter db[10];
    int i, j, queryShape, newShape;
    char queryName[50];

    for(i = 0; i < 10; i++) {
        sprintf(db[i].name, "Shifter %d", i + 1);
        db[i].shape = rand() % 5 + 1;
        db[i].id = i + 1;
    }

    while(1) {
        printf("\nEnter name of shape shifter to query: ");
        scanf("%s", queryName);
        for(i = 0; i < 10; i++) {
            if(strcmp(queryName, db[i].name) == 0) {
                printShape(db[i]);
                break;
            }
        }

        printf("\nEnter new shape for %s: ", queryName);
        scanf("%d", &newShape);

        for(i = 0; i < 10; i++) {
            if(strcmp(queryName, db[i].name) == 0) {
                changeShape(&db[i], newShape);
                printf("\nShape of %s has been changed to %d.\n", queryName, newShape);
                break;
            }
        }
    }

    return 0;
}