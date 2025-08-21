//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the number of days in a month
#define DAYS_IN_MONTH 30

// Define the maximum and minimum temperatures
#define MAX_TEMP 100
#define MIN_TEMP 0

// Define the maximum and minimum precipitation
#define MAX_PRECIP 10
#define MIN_PRECIP 0

// Define the number of months in a year
#define MONTHS_IN_YEAR 12

// Define the data structure for a weather record
typedef struct weather_record {
    int day;
    int month;
    int year;
    int temperature;
    int precipitation;
} weather_record;

// Function to generate a random weather record
weather_record generate_weather_record() {
    weather_record record;
    record.day = rand() % DAYS_IN_MONTH + 1;
    record.month = rand() % MONTHS_IN_YEAR + 1;
    record.year = rand() % 100 + 1;
    record.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    record.precipitation = rand() % (MAX_PRECIP - MIN_PRECIP + 1) + MIN_PRECIP;
    return record;
}

// Function to print a weather record
void print_weather_record(weather_record record) {
    printf("Date: %d/%d/%d\n", record.day, record.month, record.year);
    printf("Temperature: %d degrees Fahrenheit\n", record.temperature);
    printf("Precipitation: %d inches\n\n", record.precipitation);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random weather record
    weather_record record = generate_weather_record();

    // Print the weather record
    print_weather_record(record);

    return 0;
}