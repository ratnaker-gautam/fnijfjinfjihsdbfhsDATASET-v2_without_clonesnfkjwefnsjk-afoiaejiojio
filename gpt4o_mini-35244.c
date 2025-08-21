//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_MONTH 30
#define NUM_MONTHS 12

// Weather Data Structure
typedef struct {
    int day;        // Day of the month
    int month;      // Month of the year
    float temperature;  // Temperature in Celsius
    float humidity;     // Humidity in percentage
    float windSpeed;    // Wind speed in km/h
} WeatherData;

// Function to generate random temperature based on month
float generateTemperature(int month) {
    switch(month) {
        case 0: // January
        case 1: // February
            return (rand() % 10) - 5; // Temp: -5 to 5
        case 2: // March
        case 3: // April
            return (rand() % 15) + 5; // Temp: 5 to 20
        case 4: // May
        case 5: // June
            return (rand() % 20) + 15; // Temp: 15 to 35
        case 6: // July
        case 7: // August
            return (rand() % 25) + 20; // Temp: 20 to 45
        case 8: // September
        case 9: // October
            return (rand() % 15) + 10; // Temp: 10 to 25
        case 10: // November
        case 11: // December
            return (rand() % 10) - 5; // Temp: -5 to 5
        default:
            return 0.0; // Just in case
    }
}

// Function to generate random humidity
float generateHumidity() {
    return (rand() % 101); // Humidity: 0% - 100%
}

// Function to generate random wind speed
float generateWindSpeed() {
    return (rand() % 101); // Wind Speed: 0 to 100 km/h
}

// Function to generate the weather for a month
void generateMonthlyWeather(WeatherData monthData[NUM_MONTHS][DAYS_IN_MONTH], int month) {
    for (int day = 0; day < DAYS_IN_MONTH; day++) {
        monthData[month][day].day = day + 1;
        monthData[month][day].month = month + 1;
        monthData[month][day].temperature = generateTemperature(month);
        monthData[month][day].humidity = generateHumidity();
        monthData[month][day].windSpeed = generateWindSpeed();
    }
}

// Function to display weather data for a particular month
void displayWeatherForMonth(WeatherData monthData[NUM_MONTHS][DAYS_IN_MONTH], int month) {
    printf("Weather Data for Month %d:\n", month + 1);
    printf("Day\tTemp(C)\tHumidity(%%)\tWind Speed (km/h)\n");
    for (int day = 0; day < DAYS_IN_MONTH; day++) {
        printf("%d\t%.1f\t\t%.1f\t\t%.1f\n",
            monthData[month][day].day,
            monthData[month][day].temperature,
            monthData[month][day].humidity,
            monthData[month][day].windSpeed);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Initialize random seed
    WeatherData monthData[NUM_MONTHS][DAYS_IN_MONTH];

    // Generate weather data for each month
    for (int month = 0; month < NUM_MONTHS; month++) {
        generateMonthlyWeather(monthData, month);
    }

    // Display the weather data
    for (int month = 0; month < NUM_MONTHS; month++) {
        displayWeatherForMonth(monthData, month);
        printf("\n");
    }

    return 0;
}