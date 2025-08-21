//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: futuristic
// Welcome to the Neo-Cybernetic Clustering Constellation

// Importing cosmic modules...
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Defining the celestial bodies (data points)
typedef struct CelestialBody {
    double x, y, z;
} CelestialBody;

// Establishing the cosmic neighborhood (cluster)
typedef struct CosmicNeighborhood {
    CelestialBody centroid;
    CelestialBody* members;
    int num_members;
} CosmicNeighborhood;

// Calculating the cosmic distance (Euclidean distance)
double cosmicDistance(CelestialBody body1, CelestialBody body2) {
    return sqrt(pow(body2.x - body1.x, 2) + pow(body2.y - body1.y, 2) + pow(body2.z - body1.z, 2));
}

// Assigning celestial bodies to their cosmic neighborhoods
void assignBodies(CosmicNeighborhood* neighborhoods, CelestialBody* bodies, int num_bodies, int num_neighborhoods) {
    int neighborhood_index;

    for (int i = 0; i < num_bodies; i++) {
        CelestialBody body = bodies[i];

        // Identifying the closest cosmic neighborhood
        double min_distance = cosmicDistance(body, neighborhoods[0].centroid);
        neighborhood_index = 0;
        for (int j = 1; j < num_neighborhoods; j++) {
            double distance = cosmicDistance(body, neighborhoods[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                neighborhood_index = j;
            }
        }

        // Assigning the body to the closest cosmic neighborhood
        CelestialBody* members = realloc(neighborhoods[neighborhood_index].members, sizeof(CelestialBody) * (neighborhoods[neighborhood_index].num_members + 1));
        if (members != NULL) {
            members[neighborhoods[neighborhood_index].num_members++] = body;
            neighborhoods[neighborhood_index].members = members;
        } else {
            printf("Cosmic expansion error: Memory allocation failed!\n");
            exit(1);
        }
    }
}

// Refactoring the cosmic neighborhoods (updating centroids)
void refactorNeighborhoods(CosmicNeighborhood* neighborhoods, int num_neighborhoods) {
    for (int i = 0; i < num_neighborhoods; i++) {
        CelestialBody centroid = {0, 0, 0};
        for (int j = 0; j < neighborhoods[i].num_members; j++) {
            CelestialBody body = neighborhoods[i].members[j];
            centroid.x += body.x;
            centroid.y += body.y;
            centroid.z += body.z;
        }
        centroid.x /= neighborhoods[i].num_members;
        centroid.y /= neighborhoods[i].num_members;
        centroid.z /= neighborhoods[i].num_members;
        neighborhoods[i].centroid = centroid;
    }
}

// Photon-emission (outputting the results)
void printClusters(CosmicNeighborhood* neighborhoods, int num_neighborhoods) {
    printf("\nCosmic Clustering Results:\n");
    for (int i = 0; i < num_neighborhoods; i++) {
        printf("\nCluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f, %.2f)\n", neighborhoods[i].centroid.x, neighborhoods[i].centroid.y, neighborhoods[i].centroid.z);
        printf("Members:\n");
        for (int j = 0; j < neighborhoods[i].num_members; j++) {
            printf("(%.2f, %.2f, %.2f)\n", neighborhoods[i].members[j].x, neighborhoods[i].members[j].y, neighborhoods[i].members[j].z);
        }
    }
}

// Cosmic mainframe (entry point)
int main() {
    int num_bodies, num_neighborhoods;

    printf("\nEnter the number of celestial bodies: ");
    scanf("%d", &num_bodies);

    printf("\nEnter the number of cosmic neighborhoods: ");
    scanf("%d", &num_neighborhoods);

    // Genesis of celestial bodies (random data generation)
    CelestialBody* bodies = malloc(sizeof(CelestialBody) * num_bodies);
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x = rand() % 100;
        bodies[i].y = rand() % 100;
        bodies[i].z = rand() % 100;
    }

    // Formation of cosmic neighborhoods (initial centroids)
    CosmicNeighborhood* neighborhoods = malloc(sizeof(CosmicNeighborhood) * num_neighborhoods);
    for (int i = 0; i < num_neighborhoods; i++) {
        CosmicNeighborhood neighborhood;
        neighborhood.centroid.x = rand() % 100;
        neighborhood.centroid.y = rand() % 100;
        neighborhood.centroid.z = rand() % 100;
        neighborhood.num_members = 0;
        neighborhood.members = NULL;
        neighborhoods[i] = neighborhood;
    }

    // Cosmic expansion and contraction (iterations)
    int iterations = 10;
    for (int i = 0; i < iterations; i++) {
        assignBodies(neighborhoods, bodies, num_bodies, num_neighborhoods);
        refactorNeighborhoods(neighborhoods, num_neighborhoods);
    }

    // Photon-emission (output)
    printClusters(neighborhoods, num_neighborhoods);

    // Cosmic cleanup (memory deallocation)
    free(bodies);
    for (int i = 0; i < num_neighborhoods; i++) {
        free(neighborhoods[i].members);
    }
    free(neighborhoods);

    return 0;
}