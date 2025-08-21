//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the number of GPS satellites
#define NUM_SATELLITES 4

// Define the GPS satellite positions in ECEF (Earth-Centered Earth-Fixed) coordinates (x, y, z)
double satellite_positions[NUM_SATELLITES][3] = {
    {42164174, 0, 0},
    {0, 42164174, 0},
    {0, 0, 42164174},
    {-42164174, 0, 0}
};

// Define the GPS receiver position in ECEF coordinates (x, y, z)
double receiver_position[3] = {0, 0, 0};

// Define the GPS measurement data (pseudoranges) in meters
double pseudoranges[NUM_SATELLITES];

// Function to calculate the distance between two points in ECEF coordinates
double distance(double x1, double y1, double z1, double x2, double y2, double z2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) + (z1 - z2) * (z1 - z2));
}

// Function to calculate the GPS receiver position using the pseudorange measurements
void calculate_position() {
    // Solve the system of equations for the receiver position (x, y, z)
    double A[NUM_SATELLITES][4];
    double b[NUM_SATELLITES];
    for (int i = 0; i < NUM_SATELLITES; i++) {
        A[i][0] = satellite_positions[i][0] - receiver_position[0];
        A[i][1] = satellite_positions[i][1] - receiver_position[1];
        A[i][2] = satellite_positions[i][2] - receiver_position[2];
        A[i][3] = 1;
        b[i] = pseudoranges[i] - distance(satellite_positions[i][0], satellite_positions[i][1], satellite_positions[i][2], receiver_position[0], receiver_position[1], receiver_position[2]);
    }
    double x[4];
    solve_linear_system(A, b, x, NUM_SATELLITES);
    receiver_position[0] = x[0];
    receiver_position[1] = x[1];
    receiver_position[2] = x[2];
}

// Function to solve a system of linear equations using Gaussian elimination
void solve_linear_system(double A[NUM_SATELLITES][4], double b[NUM_SATELLITES], double x[4], int n) {
    // Create an augmented matrix [A | b]
    double augmented_matrix[n][n + 1];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            augmented_matrix[i][j] = A[i][j];
        }
        augmented_matrix[i][n] = b[i];
    }

    // Perform Gaussian elimination
    for (int i = 0; i < n; i++) {
        // Normalize the ith row
        double factor = 1 / augmented_matrix[i][i];
        for (int j = 0; j < n + 1; j++) {
            augmented_matrix[i][j] *= factor;
        }

        // Subtract multiples of the ith row from the other rows to zero out the ith column
        for (int j = 0; j < n; j++) {
            if (j != i) {
                double factor = augmented_matrix[j][i];
                for (int k = 0; k < n + 1; k++) {
                    augmented_matrix[j][k] -= factor * augmented_matrix[i][k];
                }
            }
        }
    }

    // Extract the solution from the augmented matrix
    for (int i = 0; i < n; i++) {
        x[i] = augmented_matrix[i][n];
    }
}

// Main function
int main() {
    // Generate random pseudorange measurements
    for (int i = 0; i < NUM_SATELLITES; i++) {
        pseudoranges[i] = EARTH_RADIUS + (rand() % 100) + 0.5;
    }

    // Calculate the GPS receiver position
    calculate_position();

    // Print the GPS receiver position
    printf("Receiver position: (%f, %f, %f)\n", receiver_position[0], receiver_position[1], receiver_position[2]);

    return 0;
}