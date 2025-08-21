//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAX_DAYS 365
#define MAX_TEMPS 100
#define MAX_WINDS 10
#define MAX_PRECIP 10

// Data types
typedef struct {
    int day;
    float temp;
    int wind;
    int precip;
} weather_data;

// Function prototypes
void generate_weather_data(weather_data* data, int num_days);
void print_weather_data(weather_data* data, int num_days);
void save_weather_data(weather_data* data, int num_days, char* filename);
void load_weather_data(weather_data* data, int* num_days, char* filename);

// Main function
int main(int argc, char* argv[]) {
    // Check if the correct number of arguments was provided
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Load the weather data from the file
    weather_data data[MAX_DAYS];
    int num_days;
    load_weather_data(data, &num_days, argv[1]);

    // Print the weather data
    print_weather_data(data, num_days);

    return 0;
}

// Function to generate weather data
void generate_weather_data(weather_data* data, int num_days) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the weather data for each day
    for (int i = 0; i < num_days; i++) {
        // Generate the day
        data[i].day = i + 1;

        // Generate the temperature
        data[i].temp = (float)(rand() % MAX_TEMPS) + 10.0;

        // Generate the wind speed
        data[i].wind = rand() % MAX_WINDS;

        // Generate the precipitation
        data[i].precip = rand() % MAX_PRECIP;
    }
}

// Function to print the weather data
void print_weather_data(weather_data* data, int num_days) {
    // Print the header
    printf("Day\tTemp\tWind\tPrecip\n");

    // Print the data for each day
    for (int i = 0; i < num_days; i++) {
        printf("%d\t%.1f\t%d\t%d\n", data[i].day, data[i].temp, data[i].wind, data[i].precip);
    }
}

// Function to save the weather data to a file
void save_weather_data(weather_data* data, int num_days, char* filename) {
    // Open the file for writing
    FILE* file = fopen(filename, "w");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error opening file %s for writing\n", filename);
        return;
    }

    // Write the weather data to the file
    for (int i = 0; i < num_days; i++) {
        fprintf(file, "%d\t%.1f\t%d\t%d\n", data[i].day, data[i].temp, data[i].wind, data[i].precip);
    }

    // Close the file
    fclose(file);
}

// Function to load the weather data from a file
void load_weather_data(weather_data* data, int* num_days, char* filename) {
    // Open the file for reading
    FILE* file = fopen(filename, "r");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error opening file %s for reading\n", filename);
        return;
    }

    // Read the weather data from the file
    int day;
    float temp;
    int wind;
    int precip;
    int i = 0;
    while (fscanf(file, "%d\t%.1f\t%d\t%d\n", &day, &temp, &wind, &precip) != EOF) {
        data[i].day = day;
        data[i].temp = temp;
        data[i].wind = wind;
        data[i].precip = precip;
        i++;
    }

    // Close the file
    fclose(file);

    // Set the number of days
    *num_days = i;
}