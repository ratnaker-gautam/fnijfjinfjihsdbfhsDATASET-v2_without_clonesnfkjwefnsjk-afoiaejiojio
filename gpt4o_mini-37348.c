//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 5000
#define MIN_YEARS 1000
#define TIMESTEPS 100

typedef struct {
    int year;
    int population;
    double gdp; // in trillions
    double happinessIndex; // scale 0.0 - 10.0
} YearData;

YearData createYearData(int year) {
    YearData data;
    data.year = year;
    data.population = rand() % 1000000000; // population range: 0 to 1 billion
    data.gdp = (double)(rand() % 2000) / 10; // GDP scale 0.0 to 200.0 trillion
    data.happinessIndex = (double)(rand() % 101) / 10; // Happiness Index scale 0.0 to 10.0
    return data;
}

void displayYearData(YearData data) {
    printf("Year: %d\n", data.year);
    printf("Population: %d\n", data.population);
    printf("GDP: %.2f trillion\n", data.gdp);
    printf("Happiness Index: %.1f\n", data.happinessIndex);
}

void timeTravelSimulation() {
    YearData history[TIMESTEPS];
    int startYear = rand() % (MAX_YEARS - MIN_YEARS) + MIN_YEARS;
    int timeTravelYear;

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You will observe statistics from the year %d.\n", startYear);

    // Generate historical data
    for (int i = 0; i < TIMESTEPS; i++) {
        history[i] = createYearData(startYear + i);
    }

    // Display statistics for each year
    for (int i = 0; i < TIMESTEPS; i++) {
        displayYearData(history[i]);
        printf("\n");
    }

    // Ask for user input for time travel
    printf("Enter a year to time travel to (between %d and %d): ", startYear, startYear + TIMESTEPS - 1);
    scanf("%d", &timeTravelYear);

    if (timeTravelYear >= startYear && timeTravelYear < startYear + TIMESTEPS) {
        printf("Time traveling to the year %d...\n", timeTravelYear);
        displayYearData(history[timeTravelYear - startYear]);
    } else {
        printf("Invalid year! Please enter a year in the specified range.\n");
    }

    // Simulating population growth, GDP rise, and happiness index evolution
    printf("\nSimulating future trends...\n");
    for (int i = TIMESTEPS; i < TIMESTEPS + 10; i++) {
        history[i % TIMESTEPS] = createYearData(startYear + i);
        history[i % TIMESTEPS].population *= 1.02; // hypothetical population growth of 2%
        history[i % TIMESTEPS].gdp *= 1.03; // hypothetical GDP growth of 3%
        history[i % TIMESTEPS].happinessIndex += 0.1; // gradual happiness improvement
        if (history[i % TIMESTEPS].happinessIndex > 10.0) {
            history[i % TIMESTEPS].happinessIndex = 10.0; // capped max happiness
        }

        printf("Year: %d\n", startYear + i);
        printf("Projected Population: %d\n", history[i % TIMESTEPS].population);
        printf("Projected GDP: %.2f trillion\n", history[i % TIMESTEPS].gdp);
        printf("Projected Happiness Index: %.1f\n", history[i % TIMESTEPS].happinessIndex);
        printf("\n");
    }

    printf("Thank you for using the Time Travel Simulator!\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    timeTravelSimulation();
    return 0;
}