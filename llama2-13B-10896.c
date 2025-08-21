//LLAMA2-13B DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HEIGHT 500
#define MAX_WIDTH 500

typedef struct {
    int x;
    int y;
    int height;
    int width;
} Forest;

Forest forests[5];

void createForest(Forest *forests, int numForests) {
    int i, j;

    for (i = 0; i < numForests; i++) {
        for (j = 0; j < 5; j++) {
            forests[i].x = rand() % (MAX_WIDTH - 10) + 5;
            forests[i].y = rand() % (MAX_HEIGHT - 10) + 5;
            forests[i].height = rand() % 20 + 10;
            forests[i].width = rand() % 20 + 10;
        }
    }
}

void drawForest(Forest *forests, int numForests) {
    int i, j;

    for (i = 0; i < numForests; i++) {
        for (j = 0; j < forests[i].height; j++) {
            printf("%c", (j % 2) ? '🌳' : '🌲');
        }
        printf("\n");
    }
}

void simulateWind(Forest *forests, int numForests) {
    int i, j;

    for (i = 0; i < numForests; i++) {
        for (j = 0; j < forests[i].height; j++) {
            if (rand() % 100 < 50) {
                forests[i].y += (rand() % 10) - 5;
            }
        }
    }
}

void simulateBirds(Forest *forests, int numForests) {
    int i, j;

    for (i = 0; i < numForests; i++) {
        for (j = 0; j < forests[i].height; j++) {
            if (rand() % 100 < 50) {
                printf("🐦");
            }
        }
    }
}

void simulateStream(Forest *forests, int numForests) {
    int i, j;

    for (i = 0; i < numForests; i++) {
        for (j = 0; j < forests[i].width; j++) {
            if (rand() % 100 < 50) {
                printf("🐠");
            }
        }
    }
}

int main() {
    srand(time(NULL));

    createForest(forests, 5);

    drawForest(forests, 5);

    simulateWind(forests, 5);

    simulateBirds(forests, 5);

    simulateStream(forests, 5);

    return 0;
}