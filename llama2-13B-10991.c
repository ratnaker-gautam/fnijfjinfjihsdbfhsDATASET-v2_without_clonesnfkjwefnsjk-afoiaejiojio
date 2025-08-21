//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 24

// Define the weather conditions
typedef struct weather_condition {
    char day[3];   // day of the week (e.g. "Mon", "Tue", etc.)
    char weather[20]; // weather condition (e.g. "sunny", "rainy", etc.)
    int temperature; // temperature in Celsius
} weather_condition_t;

// Define the weather simulation structure
typedef struct weather_simulation {
    weather_condition_t current; // current weather condition
    weather_condition_t next; // next weather condition
    int time; // current time
} weather_simulation_t;

// Function to generate a random weather condition
weather_condition_t generate_weather() {
    int day = rand() % 7; // 0-6 for Monday-Sunday
    int weather = rand() % 5; // 0-4 for sunny, rainy, etc.
    int temperature = (rand() % 20) - 10; // -10 to 10 degrees Celsius

    char day_string[3];
    sprintf(day_string, "%d", day);
    char weather_string[20];
    sprintf(weather_string, "%s", weather == 0 ? "sunny" : weather == 1 ? "rainy" : weather == 2 ? "cloudy" : weather == 3 ? "snowy" : weather == 4 ? "stormy" : "unknown");

    weather_condition_t condition = {day_string, weather_string, temperature};
    return condition;
}

// Function to simulate the weather for one day
void simulate_weather(weather_simulation_t *simulation) {
    // Increment the time
    simulation->time++;

    // Generate the next weather condition
    weather_condition_t next = generate_weather();

    // Update the current and next weather conditions
    simulation->current = next;
    simulation->next = next;
}

// Function to display the weather simulation
void display_weather(weather_simulation_t simulation) {
    // Print the current weather condition
    printf("Current Weather: %s, %d°C\n", simulation.current.day, simulation.current.temperature);

    // Print the next weather condition
    printf("Next Weather: %s, %d°C\n", simulation.next.day, simulation.next.temperature);
}

int main() {
    // Initialize the weather simulation
    weather_simulation_t simulation;
    simulation.current = generate_weather();
    simulation.next = generate_weather();
    simulation.time = 0;

    // Simulate the weather for 10 days
    for (int i = 0; i < 10; i++) {
        simulate_weather(&simulation);
    }

    // Display the final weather simulation
    display_weather(simulation);

    return 0;
}