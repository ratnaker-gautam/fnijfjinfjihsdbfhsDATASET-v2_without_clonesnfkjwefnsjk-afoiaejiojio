//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum temperature value
#define MAX_TEMP 100

// Define the temperature data structure
typedef struct {
    char location[50];
    int temp;
} Temperature;

// Define the function to add a temperature reading
void add_temp(Temperature* temps, int num_temps, char* loc, int temp) {
    if (num_temps >= MAX_TEMP) {
        printf("Error: Maximum number of temperature readings reached.\n");
        exit(1);
    }

    strcpy(temps[num_temps].location, loc);
    temps[num_temps].temp = temp;
    num_temps++;
}

// Define the function to print the temperature data
void print_temps(Temperature* temps, int num_temps) {
    if (num_temps == 0) {
        printf("No temperature readings available.\n");
    } else {
        printf("Temperature readings:\n");
        for (int i = 0; i < num_temps; i++) {
            printf("%s: %d\n", temps[i].location, temps[i].temp);
        }
    }
}

// Define the main function
int main() {
    Temperature temps[MAX_TEMP];
    int num_temps = 0;

    // Add some temperature readings
    add_temp(temps, num_temps, "New York", 25);
    add_temp(temps, num_temps, "Los Angeles", 30);
    add_temp(temps, num_temps, "Chicago", 20);

    // Print the temperature data
    print_temps(temps, num_temps);

    return 0;
}