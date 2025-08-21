//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7

typedef struct {
    char day[10];
    float temperature; // in Celsius
    float humidity;    // in percentage
    char condition[15]; // e.g., sunny, rainy, cloudy
} Weather;

void generateWeather(Weather *w, int num_days);
void printWeatherReport(Weather *w, int num_days);
void getWeatherCondition(float humidity, float temperature, char *condition);

int main() {
    Weather weekWeather[NUM_DAYS];
    
    generateWeather(weekWeather, NUM_DAYS);
    printWeatherReport(weekWeather, NUM_DAYS);

    return 0;
}

void generateWeather(Weather *w, int num_days) {
    const char *days[NUM_DAYS] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    srand(time(NULL)); // Seed the random number generator with the current time
    
    for (int i = 0; i < num_days; i++) {
        strcpy(w[i].day, days[i]);
        w[i].temperature = ((rand() % 401) / 10.0) - 10; // generates temperature between -10 and 30 degrees Celsius
        w[i].humidity = rand() % 101; // generates humidity percentage between 0 and 100
        getWeatherCondition(w[i].humidity, w[i].temperature, w[i].condition);
    }
}

void printWeatherReport(Weather *w, int num_days) {
    printf("Weather Report for the Next Week:\n");
    printf("-------------------------------------\n");
    printf("%-10s  %-12s  %-8s  %-10s\n", "Day", "Temperature", "Humidity", "Condition");
    printf("-------------------------------------\n");

    for (int i = 0; i < num_days; i++) {
        printf("%-10s  %-12.1f  %-8.1f  %-10s\n", w[i].day, w[i].temperature, w[i].humidity, w[i].condition);
    }
}

void getWeatherCondition(float humidity, float temperature, char *condition) {
    if (temperature > 25.0 && humidity < 60) {
        strcpy(condition, "Sunny");
    } else if (temperature < 15.0 && humidity > 70) {
        strcpy(condition, "Rainy");
    } else if (humidity > 50) {
        strcpy(condition, "Cloudy");
    } else {
        strcpy(condition, "Clear");
    }
}