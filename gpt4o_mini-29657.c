//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float temperature;
    float humidity;
} City;

void addCity(City cities[], int *count);
void displayCities(City cities[], int count);
void searchCity(City cities[], int count);
void sortCitiesByTemperature(City cities[], int count);
void saveDataToFile(City cities[], int count);
void loadDataFromFile(City cities[], int *count);

int main() {
    City cities[MAX_CITIES];
    int cityCount = 0;
    int choice;

    loadDataFromFile(cities, &cityCount);

    do {
        printf("\n--- Weather Data Management ---\n");
        printf("1. Add City\n");
        printf("2. Display Cities\n");
        printf("3. Search City\n");
        printf("4. Sort Cities by Temperature\n");
        printf("5. Save Data to File\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addCity(cities, &cityCount);
                break;
            case 2:
                displayCities(cities, cityCount);
                break;
            case 3:
                searchCity(cities, cityCount);
                break;
            case 4:
                sortCitiesByTemperature(cities, cityCount);
                break;
            case 5:
                saveDataToFile(cities, cityCount);
                break;
            case 6:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void addCity(City cities[], int *count) {
    if (*count >= MAX_CITIES) {
        printf("Cannot add more cities, limit reached.\n");
        return;
    }
    
    City newCity;
    printf("Enter city name: ");
    getchar(); // Clear newline buffer
    fgets(newCity.name, MAX_NAME_LENGTH, stdin);
    newCity.name[strcspn(newCity.name, "\n")] = '\0'; // Remove newline character

    printf("Enter temperature (°C): ");
    scanf("%f", &newCity.temperature);

    printf("Enter humidity (%%): ");
    scanf("%f", &newCity.humidity);
    
    cities[*count] = newCity;
    (*count)++;
    printf("City added successfully!\n");
}

void displayCities(City cities[], int count) {
    if (count == 0) {
        printf("No cities to display.\n");
        return;
    }
    
    printf("\nCities Information:\n");
    printf("%-20s %-12s %-12s\n", "City Name", "Temperature", "Humidity");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-12.2f %-12.2f\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }
}

void searchCity(City cities[], int count) {
    char cityName[MAX_NAME_LENGTH];
    printf("Enter city name to search: ");
    getchar(); // Clear newline buffer
    fgets(cityName, MAX_NAME_LENGTH, stdin);
    cityName[strcspn(cityName, "\n")] = '\0'; // Remove newline character

    for (int i = 0; i < count; i++) {
        if (strcmp(cities[i].name, cityName) == 0) {
            printf("City found: %s, Temperature: %.2f°C, Humidity: %.2f%%\n",
                   cities[i].name, cities[i].temperature, cities[i].humidity);
            return;
        }
    }
    printf("City not found.\n");
}

void sortCitiesByTemperature(City cities[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (cities[j].temperature > cities[j + 1].temperature) {
                City temp = cities[j];
                cities[j] = cities[j + 1];
                cities[j + 1] = temp;
            }
        }
    }
    printf("Cities sorted by temperature.\n");
}

void saveDataToFile(City cities[], int count) {
    FILE *file = fopen("weather_data.txt", "w");
    if (file == NULL) {
        printf("Failed to open file for saving data.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f,%.2f\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }
    fclose(file);
    printf("Data saved to 'weather_data.txt'\n");
}

void loadDataFromFile(City cities[], int *count) {
    FILE *file = fopen("weather_data.txt", "r");
    if (file == NULL) {
        printf("No previous data file found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f,%f\n", cities[*count].name, &cities[*count].temperature, &cities[*count].humidity) == 3) {
        (*count)++;
        if (*count >= MAX_CITIES) break;
    }
    fclose(file);
    printf("Loaded %d cities from 'weather_data.txt'\n", *count);
}