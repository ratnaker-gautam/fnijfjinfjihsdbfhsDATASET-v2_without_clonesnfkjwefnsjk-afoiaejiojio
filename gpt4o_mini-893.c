//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONDITIONS 100
#define TEMP_MIN -30
#define TEMP_MAX 50
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

typedef struct WeatherCondition {
    int temperature;
    int humidity;
    struct WeatherCondition *next;
} WeatherCondition;

WeatherCondition* create_condition(int temperature, int humidity) {
    WeatherCondition* new_condition = (WeatherCondition*)malloc(sizeof(WeatherCondition));
    if (new_condition) {
        new_condition->temperature = temperature;
        new_condition->humidity = humidity;
        new_condition->next = NULL;
    }
    return new_condition;
}

void add_condition(WeatherCondition** head, int temperature, int humidity) {
    WeatherCondition* new_condition = create_condition(temperature, humidity);
    if (*head == NULL) {
        *head = new_condition;
    } else {
        WeatherCondition* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_condition;
    }
}

void print_conditions(WeatherCondition* head) {
    WeatherCondition* temp = head;
    printf("Weather Conditions:\n");
    while (temp != NULL) {
        printf("Temperature: %d°C, Humidity: %d%%\n", temp->temperature, temp->humidity);
        temp = temp->next;
    }
}

void free_conditions(WeatherCondition* head) {
    WeatherCondition* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int random_temperature() {
    return (rand() % (TEMP_MAX - TEMP_MIN + 1)) + TEMP_MIN;
}

int random_humidity() {
    return (rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1)) + HUMIDITY_MIN;
}

int main() {
    WeatherCondition* weather_records = NULL;
    srand(time(NULL));

    for (int i = 0; i < MAX_CONDITIONS; i++) {
        int temperature = random_temperature();
        int humidity = random_humidity();
        add_condition(&weather_records, temperature, humidity);
    }

    print_conditions(weather_records);
    free_conditions(weather_records);

    return 0;
}