//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int dir;
    int status;
    int dest;
    int time;
} Baggage;

int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void initBaggage(Baggage *baggage) {
    baggage->x = randInt(0, 19);
    baggage->y = randInt(0, 9);
    baggage->dir = randInt(0, 3);
    baggage->status = 0;
    baggage->dest = randInt(0, 9);
    baggage->time = randInt(1, 10);
}

void moveBaggage(Baggage *baggage) {
    switch (baggage->dir) {
        case 0:
            baggage->y++;
            break;
        case 1:
            baggage->x++;
            break;
        case 2:
            baggage->y--;
            break;
        case 3:
            baggage->x--;
            break;
    }
    if (baggage->x < 0 || baggage->x >= 20 || baggage->y < 0 || baggage->y >= 10) {
        baggage->status = 1;
    }
}

void printBaggage(Baggage *baggage) {
    printf("Baggage %d: (%d, %d) dir: %d status: %d dest: %d time: %d\n", baggage->dest, baggage->x, baggage->y, baggage->dir, baggage->status, baggage->dest, baggage->time);
}

int main() {
    srand(time(NULL));
    Baggage baggage[10];
    for (int i = 0; i < 10; i++) {
        initBaggage(&baggage[i]);
    }
    int conveyorBelt[20][10];
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            conveyorBelt[i][j] = -1;
        }
    }
    int numBaggage = 0;
    int baggageCount = 0;
    while (numBaggage < 10) {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                if (conveyorBelt[i][j] == -1) {
                    conveyorBelt[i][j] = numBaggage;
                    baggage[numBaggage].x = i;
                    baggage[numBaggage].y = j;
                    numBaggage++;
                }
            }
        }
        for (int i = 0; i < 10; i++) {
            if (baggage[i].status == 0) {
                baggage[i].status = 1;
                baggageCount++;
            }
        }
        for (int i = 0; i < 10; i++) {
            if (baggage[i].status == 1) {
                printBaggage(&baggage[i]);
            }
        }
    }
    return 0;
}