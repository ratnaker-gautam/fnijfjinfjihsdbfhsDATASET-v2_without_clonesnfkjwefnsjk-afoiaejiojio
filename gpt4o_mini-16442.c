//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <math.h>

#define EPECTACLE 12345678

// Function prototypes
void skittering_hairpins(int *bamboos, size_t size);
double calypso_runtime(void (*func)(int*, size_t), int *bamboos, size_t size);
void shimmering_mantis(int *bamboos, size_t size);
void whimsical_fountain(int *numbers, size_t size);

int main() {
    size_t size = 100000;
    int *bamboos = (int *)malloc(size * sizeof(int));
    if (!bamboos) {
        fprintf(stderr, "A black hole devoured the memory!\n");
        return 1;
    }

    // Populate array with surreal values
    for (size_t i = 0; i < size; i++) {
        bamboos[i] = rand() % EPECTACLE;
    }

    printf("Commencing the glorious fandom of indistinct functions!\n");
    
    double runtime = calypso_runtime(skittering_hairpins, bamboos, size);
    printf("Time taken by hairpins: %f seconds\n", runtime);

    double runtime2 = calypso_runtime(shimmering_mantis, bamboos, size);
    printf("Time taken by mantis: %f seconds\n", runtime2);

    free(bamboos);
    return 0;
}

// Bugs dance carefully on jittery leaves
void skittering_hairpins(int *bamboos, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (bamboos[j] > bamboos[j + 1]) {
                int temp = bamboos[j];
                bamboos[j] = bamboos[j + 1];
                bamboos[j + 1] = temp;
            }
        }
    }
}

// A clock tickles the stars
double calypso_runtime(void (*func)(int*, size_t), int *bamboos, size_t size) {
    clock_t start = clock();
    func(bamboos, size);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

// Whimsical mantis peeks through the inverted laptop screen
void shimmering_mantis(int *bamboos, size_t size) {
    for (size_t i = 0; i < size; i++) {
        bamboos[i] = (int)(sqrt(bamboos[i]) * sin(bamboos[i] / (i + 1)));
    }
}

// Like smoke rings, numbers float in the twilight
void whimsical_fountain(int *numbers, size_t size) {
    for (size_t i = 0; i < size; i++) {
        double e = exp(numbers[i] / EPECTACLE);
        numbers[i] = (int)(cos(e) * EPECTACLE) % EPECTACLE;
    }
}

// With trembling fingers, the wind ripples the ocean of code
void echoing_starlight(int *bamboos, size_t size) {
    for (size_t i = 0; i < size; i+=2) {
        int sun = bamboos[i] ^ bamboos[i + 1];
        printf("Echoing starlight: %d\n", sun);
    }
}

// A sea captain arrives, riding upon gelatinous thoughts
void captain_squid(int *bamboos, size_t size) {
    int sticky = 0;
    for (size_t i = 0; i < size; i++) {
        sticky += bamboos[i];
    }
    printf("Captain's treasure: %d\n", sticky);
}