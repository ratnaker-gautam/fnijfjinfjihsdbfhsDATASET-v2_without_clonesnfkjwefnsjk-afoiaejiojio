//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_KINGDOMS 100
#define MAX_PEASANTS 1000
#define DIMENSIONS 2

typedef struct {
    int id;
    double position[DIMENSIONS];
} Peasant;

typedef struct {
    int id;
    double center[DIMENSIONS];
    int count; // Number of peasants in this kingdom
    Peasant *peasants[MAX_PEASANTS];
} Kingdom;

void initialize_peasants(Peasant peasants[], int n) {
    for (int i = 0; i < n; i++) {
        peasants[i].id = i;
        peasants[i].position[0] = rand() % 100; // X coordinate
        peasants[i].position[1] = rand() % 100; // Y coordinate
    }
}

void print_peasants(Peasant peasants[], int n) {
    printf("Peasants' Positions:\n");
    for (int i = 0; i < n; i++) {
        printf("Peasant %d: (%.2f, %.2f)\n", peasants[i].id, peasants[i].position[0], peasants[i].position[1]);
    }
}

double calculate_distance(double a[], double b[]) {
    return sqrt(pow(a[0] - b[0], 2) + pow(a[1] - b[1], 2));
}

void assign_peasants_to_kingdoms(Peasant peasants[], int peasant_count, Kingdom kingdoms[], int k) {
    for (int i = 0; i < peasant_count; i++) {
        double min_distance = INFINITY;
        int closest_kingdom = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(peasants[i].position, kingdoms[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                closest_kingdom = j;
            }
        }

        kingdoms[closest_kingdom].peasants[kingdoms[closest_kingdom].count++] = &peasants[i];
    }
}

void update_kingdom_centers(Kingdom kingdoms[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < kingdoms[i].count; j++) {
            sum_x += kingdoms[i].peasants[j]->position[0];
            sum_y += kingdoms[i].peasants[j]->position[1];
        }
        if (kingdoms[i].count > 0) {
            kingdoms[i].center[0] = sum_x / kingdoms[i].count;
            kingdoms[i].center[1] = sum_y / kingdoms[i].count;
        }
    }
}

void print_kingdoms(Kingdom kingdoms[], int k) {
    printf("\nKingdoms and their Peasants:\n");
    for (int i = 0; i < k; i++) {
        printf("Kingdom %d (Center: %.2f, %.2f): ", kingdoms[i].id, kingdoms[i].center[0], kingdoms[i].center[1]);
        for (int j = 0; j < kingdoms[i].count; j++) {
            printf("%d ", kingdoms[i].peasants[j]->id);
        }
        printf("\n");
    }
}

int main() {
    srand(42); // Seeding the random number generator
    int peasant_count = 50; // Total peasants in the lands
    int k = 5; // Number of kingdoms to form

    Peasant peasants[MAX_PEASANTS];
    Kingdom kingdoms[MAX_KINGDOMS];

    // Initialize peasants with random positions
    initialize_peasants(peasants, peasant_count);
    print_peasants(peasants, peasant_count);

    // Initialize kingdoms with random centers
    for (int i = 0; i < k; i++) {
        kingdoms[i].id = i;
        kingdoms[i].center[0] = rand() % 100;
        kingdoms[i].center[1] = rand() % 100;
        kingdoms[i].count = 0; // Reset count for each kingdom
    }

    // K-Means Clustering Algorithm
    int iterations = 10; // Number of iterations for clustering
    for (int iteration = 0; iteration < iterations; iteration++) {
        // Assign peasants to the closest kingdom
        for (int i = 0; i < k; i++) {
            kingdoms[i].count = 0; // Reset the peasants count in each kingdom
        }
        assign_peasants_to_kingdoms(peasants, peasant_count, kingdoms, k);

        // Update the centers of each kingdom based on assigned peasants
        update_kingdom_centers(kingdoms, k);
        print_kingdoms(kingdoms, k);
    }

    printf("The realm is now unified under the newly formed kingdoms!\n");
    return 0;
}