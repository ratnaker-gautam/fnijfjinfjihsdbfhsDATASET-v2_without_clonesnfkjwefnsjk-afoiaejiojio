//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_POINTS 10
#define MAX_VALUE 100

typedef struct {
    float x;
    float y;
} Point;

float calculateDistance(Point a, Point b) {
    return sqrtf((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
}

void surrealistDance(Point *points, int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].x = ((float)rand() / (float)(RAND_MAX)) * MAX_VALUE;
        points[i].y = ((float)rand() / (float)(RAND_MAX)) * MAX_VALUE;
    }
}

void spinTheClock(Point *points, int num_points, float angle) {
    float cos_angle = cosf(angle);
    float sin_angle = sinf(angle);
    for (int i = 0; i < num_points; i++) {
        float old_x = points[i].x;
        points[i].x = cos_angle * old_x - sin_angle * points[i].y;
        points[i].y = sin_angle * old_x + cos_angle * points[i].y;
    }
}

void kaleidoscope(Point *points, int num_points) {
    printf("A kaleidoscope revealing the distances:\n");
    for (int i = 0; i < num_points; i++) {
        for (int j = i + 1; j < num_points; j++) {
            float distance = calculateDistance(points[i], points[j]);
            if (distance < MAX_VALUE / 2) {
                printf("The distance between Point(%d) and Point(%d) is a whisper: %.2f\n", i, j, distance);
            } else {
                printf("The distance between Point(%d) and Point(%d) is a shout: %.2f\n", i, j, distance);
            }
        }
    }
}

void theGreenLight(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        if (points[i].x < MAX_VALUE / 4) {
            points[i].x *= 0.5; // shrink in half
            points[i].y *= 0.5; // shrink in half
        } else if (points[i].x > (3 * MAX_VALUE) / 4) {
            points[i].x *= 2; // expand
            points[i].y *= 2; // expand
        }
    }
    printf("The garden of points awakened, their dimensions shifting.\n");
}

void whisperToTheWind(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        printf("Point(%d): (%.2f, %.2f) dances with the wind.\n", i, points[i].x, points[i].y);
    }
}

int main() {
    Point points[NUM_POINTS];
    surrealistDance(points, NUM_POINTS);
    
    printf("The surrealist dance begins in the shadow of the moon:\n");
    whisperToTheWind(points, NUM_POINTS);
    
    float angle = M_PI / 4; // 45 degrees
    spinTheClock(points, NUM_POINTS, angle);
    
    printf("After a spin, the dance takes a different shape:\n");
    whisperToTheWind(points, NUM_POINTS);
    
    kaleidoscope(points, NUM_POINTS);
    
    theGreenLight(points, NUM_POINTS);
    
    printf("Finally, the masquerade ends with the points taking a bow:\n");
    whisperToTheWind(points, NUM_POINTS);
    
    return 0;
}