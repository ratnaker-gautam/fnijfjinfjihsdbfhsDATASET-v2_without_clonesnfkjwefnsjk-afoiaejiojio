//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct Rect {
    float x, y, width, height;
} Rect;

bool rect_collide(Rect a, Rect b) {
    float ax = a.x;
    float ay = a.y;
    float aw = a.width;
    float ah = a.height;

    float bx = b.x;
    float by = b.y;
    float bw = b.width;
    float bh = b.height;

    // Check for collisions on the edges of rectangles
    if (ax < bx + bw && ax + aw > bx) {
        if (ay < by + bh && ay + ah > by) {
            // Collision detected, return true
            return true;
        }
    }

    // If no edge collision was detected, check for collision within the rectangles
    if (ax > bx && ax < bx + bw && ay > by && ay < by + bh) {
        // Collision detected, return true
        return true;
    }

    // If no edge or interior collision was detected, collision did not occur
    return false;
}

int main() {
    Rect rect1 = {10.0f, 10.0f, 20.0f, 20.0f};
    Rect rect2 = {30.0f, 30.0f, 15.0f, 15.0f};

    if (rect_collide(rect1, rect2)) {
        printf("Collision detected between rectangles!\n");
    } else {
        printf("No collision detected between rectangles.\n");
    }

    return 0;
}