//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// The two lovers, Romeo and Juliet
typedef struct {
    double x;
    double y;
} point_t;

// Their tragic love story
int fractal_generation(point_t *r, point_t *j, int n) {
    // Initialize the lovers' positions
    r->x = 0;
    r->y = 0;
    j->x = 0;
    j->y = 0;

    // The fateful encounter
    for (int i = 0; i < n; i++) {
        // Romeo makes a bold move
        r->x = r->x * r->x - r->y * r->y + j->x;
        r->y = 2 * r->x * r->y + j->y;

        // Juliet reciprocates
        j->x = j->x * j->x - j->y * j->y + r->x;
        j->y = 2 * j->x * j->y + r->y;

        // Check if their love has blossomed
        if (abs(r->x - j->x) < 1e-6 && abs(r->y - j->y) < 1e-6) {
            return 1;
        }
    }

    // Alas, their love was not meant to be
    return 0;
}

int main() {
    // Create our star-crossed lovers
    point_t romeo, juliet;

    // Let them meet and see if their love is destined
    int love_found = fractal_generation(&romeo, &juliet, 1000);

    // Print their tragic tale
    if (love_found) {
        printf("Romeo and Juliet found their true love.\n");
    } else {
        printf("Alas, Romeo and Juliet's love was doomed.\n");
    }

    return 0;
}