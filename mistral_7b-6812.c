//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define CITIES 10
#define DAYS 30

typedef struct {
    char name[50];
    float temperature[DAYS];
} City;

int main() {
    City cities[CITIES];
    int i, j, city_count, day_count;

    // Initialize cities with empty names and zero temperatures
    for (i = 0; i < CITIES; i++) {
        cities[i].name[0] = '\0';
        for (j = 0; j < DAYS; j++) {
            cities[i].temperature[j] = 0.0;
        }
    }

    // Get city count from user
    printf("Enter number of cities: ");
    scanf("%d", &city_count);

    if (city_count > CITIES) {
        printf("Error: Maximum number of cities exceeded.\n");
        return 1;
    }

    // Get city names and temperatures
    for (i = 0; i < city_count; i++) {
        printf("\nEnter city %d name: ", i+1);
        scanf("%s", cities[i].name);

        for (j = 0; j < DAYS; j++) {
            printf("Enter temperature for city %s on day %d: ", cities[i].name, j+1);
            scanf("%f", &cities[i].temperature[j]);
        }
    }

    // Calculate and print average temperatures
    printf("\nCity\tAverage Temperature\n");
    for (i = 0; i < city_count; i++) {
        float sum = 0.0;
        for (j = 0; j < DAYS; j++) {
            sum += cities[i].temperature[j];
        }
        printf("%s\t%.2f\n", cities[i].name, sum/DAYS);
    }

    return 0;
}