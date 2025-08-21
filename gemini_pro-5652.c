//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_TEMP 100
#define MIN_TEMP -10

// Create a 2D array to store the temperature values
int temps[HEIGHT][WIDTH];

// Function to generate random temperature values
void generate_temps() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            temps[i][j] = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        }
    }
}

// Function to calculate the average temperature
float calculate_avg_temp() {
    float sum = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            sum += temps[i][j];
        }
    }
    return sum / (HEIGHT * WIDTH);
}

// Function to find the maximum temperature
int find_max_temp() {
    int max_temp = temps[0][0];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (temps[i][j] > max_temp) {
                max_temp = temps[i][j];
            }
        }
    }
    return max_temp;
}

// Function to find the minimum temperature
int find_min_temp() {
    int min_temp = temps[0][0];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (temps[i][j] < min_temp) {
                min_temp = temps[i][j];
            }
        }
    }
    return min_temp;
}

// Function to print the temperature values
void print_temps() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", temps[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the temperature values
    generate_temps();

    // Calculate the average temperature
    float avg_temp = calculate_avg_temp();

    // Find the maximum temperature
    int max_temp = find_max_temp();

    // Find the minimum temperature
    int min_temp = find_min_temp();

    // Print the temperature values
    print_temps();

    // Print the average, maximum, and minimum temperatures
    printf("Average temperature: %.2f\n", avg_temp);
    printf("Maximum temperature: %d\n", max_temp);
    printf("Minimum temperature: %d\n", min_temp);

    return 0;
}