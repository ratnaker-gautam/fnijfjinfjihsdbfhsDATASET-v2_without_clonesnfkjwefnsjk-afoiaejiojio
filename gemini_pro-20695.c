//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Speed of light in kilometers per second
#define SPEED_OF_LIGHT 299792

// Maximum number of satellites visible
#define MAX_SAT 12

// Structure representing a GPS satellite
typedef struct {
    int id;
    double x;
    double y;
    double z;
    double t;
} Satellite;

// Global variables
Satellite sats[MAX_SAT];
int num_sats;
double lat, lon, alt;

// Function to generate a random GPS satellite
Satellite generate_satellite() {
    Satellite sat;
    sat.id = rand() % 32;
    sat.x = (rand() % 20000000 - 10000000) * 1e3;
    sat.y = (rand() % 20000000 - 10000000) * 1e3;
    sat.z = (rand() % 20000000 - 10000000) * 1e3;
    sat.t = rand() % 10000000;
    return sat;
}

// Function to simulate GPS navigation
void gps_navigation() {
    // Generate random GPS satellites
    for (int i = 0; i < MAX_SAT; i++) {
        sats[i] = generate_satellite();
    }

    // Calculate the number of visible satellites
    num_sats = 0;
    for (int i = 0; i < MAX_SAT; i++) {
        double dist = sqrt(pow(sats[i].x - lat, 2) + pow(sats[i].y - lon, 2) + pow(sats[i].z - alt, 2));
        if (dist < EARTH_RADIUS * 1000) {
            num_sats++;
        }
    }

    // Calculate the position of the receiver
    double A[num_sats][num_sats + 1];
    double b[num_sats];
    for (int i = 0; i < num_sats; i++) {
        for (int j = 0; j < num_sats; j++) {
            A[i][j] = (i == j) ? 1 : 0;
        }
        A[i][num_sats] = sats[i].t - (sqrt(pow(sats[i].x - lat, 2) + pow(sats[i].y - lon, 2) + pow(sats[i].z - alt, 2)) / SPEED_OF_LIGHT);
        b[i] = sats[i].t;
    }
    double x[num_sats + 1];
    gauss_jordan(A, b, x, num_sats);
    lat = x[0];
    lon = x[1];
    alt = x[2];
}

// Function to implement Gauss-Jordan elimination
void gauss_jordan(double A[num_sats][num_sats + 1], double b[num_sats], double x[num_sats + 1], int n) {
    for (int i = 0; i < n; i++) {
        // Find the pivot row
        int pivot_row = i;
        for (int j = i + 1; j < n; j++) {
            if (fabs(A[j][i]) > fabs(A[pivot_row][i])) {
                pivot_row = j;
            }
        }

        // Swap the pivot row with the current row
        for (int k = 0; k < n + 1; k++) {
            double temp = A[i][k];
            A[i][k] = A[pivot_row][k];
            A[pivot_row][k] = temp;
        }

        // Divide the pivot row by the pivot element
        double pivot = A[i][i];
        for (int k = 0; k < n + 1; k++) {
            A[i][k] /= pivot;
        }

        // Subtract multiples of the pivot row from the other rows
        for (int j = 0; j < n; j++) {
            if (j != i) {
                double factor = A[j][i];
                for (int k = 0; k < n + 1; k++) {
                    A[j][k] -= factor * A[i][k];
                }
            }
        }
    }

    // Solve the system of equations
    for (int i = 0; i < n; i++) {
        x[i] = b[i];
    }
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            x[i] -= A[i][j] * x[j];
        }
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Simulate GPS navigation
    gps_navigation();

    // Print the results
    printf("Latitude: %.6f\n", lat);
    printf("Longitude: %.6f\n", lon);
    printf("Altitude: %.6f\n", alt);

    return 0;
}