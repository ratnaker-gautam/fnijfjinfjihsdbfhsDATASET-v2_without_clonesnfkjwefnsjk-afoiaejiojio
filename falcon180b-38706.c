//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 10

typedef struct {
    char name[20];
    int x;
    int y;
} City;

typedef struct {
    char name[10];
    int icon;
} WeatherType;

City cities[MAX_CITIES];
WeatherType weather_types[MAX_WEATHER_TYPES];

int num_cities = 0;
int num_weather_types = 0;

void init() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].name[0] = '\0';
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
    }

    num_cities = 0;

    for (int i = 0; i < MAX_WEATHER_TYPES; i++) {
        weather_types[i].name[0] = '\0';
        weather_types[i].icon = i + 1;
    }

    num_weather_types = 0;
}

void add_city() {
    printf("Enter city name: ");
    scanf("%s", cities[num_cities].name);

    printf("Enter city coordinates (x y): ");
    scanf("%d %d", &cities[num_cities].x, &cities[num_cities].y);

    num_cities++;
}

void add_weather_type() {
    printf("Enter weather type name: ");
    scanf("%s", weather_types[num_weather_types].name);

    num_weather_types++;
}

void simulate_weather() {
    int current_weather_type = rand() % num_weather_types;

    for (int i = 0; i < num_cities; i++) {
        int distance = abs(cities[i].x - 50) + abs(cities[i].y - 50);

        if (distance <= 30) {
            printf("%s is experiencing %s weather.\n", cities[i].name, weather_types[current_weather_type].name);
        } else if (distance <= 60) {
            printf("%s is experiencing mild %s weather.\n", cities[i].name, weather_types[current_weather_type].name);
        } else {
            printf("%s is not affected by the weather.\n", cities[i].name);
        }
    }
}

int main() {
    init();

    int choice;

    do {
        printf("1. Add city\n2. Add weather type\n3. Simulate weather\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_city();
            break;

        case 2:
            add_weather_type();
            break;

        case 3:
            simulate_weather();
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}