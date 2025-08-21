//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMP 100
#define MIN_TEMP -40

// Function prototypes
void generate_random_temperatures(int *temperatures, int size);
void display_temperatures(const int *temperatures, int size);
float calculate_average(const int *temperatures, int size);
void alert_if_abnormal(float average_temp);

int main() {
    const int size = 10;
    int temperatures[size];
    
    printf("Welcome to the Amazing Temperature Monitor!\n");
    printf("Generating some surprise temperatures...\n");

    // Generate random temperatures
    generate_random_temperatures(temperatures, size);
    
    // Display the generated temperatures
    display_temperatures(temperatures, size);
    
    // Calculate and display the average temperature
    float average_temp = calculate_average(temperatures, size);
    printf("The average temperature is: %.2f °C\n", average_temp);
    
    // Alert if the average temperature is abnormal
    alert_if_abnormal(average_temp);
    
    printf("Thank you for using the Amazing Temperature Monitor! Goodbye!\n");
    return 0;
}

void generate_random_temperatures(int *temperatures, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; ++i) {
        temperatures[i] = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    }
}

void display_temperatures(const int *temperatures, int size) {
    printf("The temperatures generated are:\n");
    for (int i = 0; i < size; ++i) {
        printf("Temperature %d: %d °C\n", i + 1, temperatures[i]);
        sleep(1); // Pausing for suspense!
    }
    printf("\n");
}

float calculate_average(const int *temperatures, int size) {
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += temperatures[i];
    }
    return (float) sum / size;
}

void alert_if_abnormal(float average_temp) {
    printf("Analyzing average temperature...\n");
    sleep(2); // Extra suspense!

    if (average_temp > 75) {
        printf("🚨 Alert! The temperature is extremely high! (Average: %.2f °C)\n", average_temp);
    } else if (average_temp < 0) {
        printf("🚨 Alert! The temperature is freezing cold! (Average: %.2f °C)\n", average_temp);
    } else {
        printf("All is well! The average temperature is normal. (Average: %.2f °C)\n", average_temp);
    }
}