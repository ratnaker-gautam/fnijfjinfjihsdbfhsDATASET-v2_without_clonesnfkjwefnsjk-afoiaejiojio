//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_DETECTION_POINTS 10

typedef struct IntrusionDetectionPoint {
    int x;
    int y;
    int flag;
} IntrusionDetectionPoint;

IntrusionDetectionPoint points[MAX_DETECTION_POINTS];

void initializePoints() {
    for (int i = 0; i < MAX_DETECTION_POINTS; i++) {
        points[i].x = -1;
        points[i].y = -1;
        points[i].flag = 0;
    }
}

void setPoint(int x, int y) {
    for (int i = 0; i < MAX_DETECTION_POINTS; i++) {
        if (points[i].x == x && points[i].y == y) {
            points[i].flag = 1;
            return;
        }
    }

    points[MAX_DETECTION_POINTS - 1].x = x;
    points[MAX_DETECTION_POINTS - 1].y = y;
    points[MAX_DETECTION_POINTS - 1].flag = 1;
}

int main() {
    initializePoints();

    // Set points
    setPoint(10, 20);
    setPoint(15, 30);
    setPoint(20, 40);

    // Check points
    for (int i = 0; i < MAX_DETECTION_POINTS; i++) {
        if (points[i].flag) {
            printf("Point (%d, %d) is flagged!\n", points[i].x, points[i].y);
        }
    }

    return 0;
}