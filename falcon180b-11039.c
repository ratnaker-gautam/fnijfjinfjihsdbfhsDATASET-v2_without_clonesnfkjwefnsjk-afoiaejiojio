//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMPERATURES 100

struct temperature_data {
    char name[50];
    int id;
    double temperature;
    time_t timestamp;
};

void add_temperature_data(struct temperature_data *data, int count, double temp) {
    if (count >= MAX_TEMPERATURES) {
        printf("Error: Maximum temperature data reached.\n");
        return;
    }

    data[count].id = count + 1;
    strcpy(data[count].name, "Temperature");
    data[count].temperature = temp;
    data[count].timestamp = time(NULL);

    printf("Temperature data added successfully.\n");
}

void display_temperature_data(struct temperature_data *data, int count) {
    printf("Temperature Data:\n");
    printf("ID\tName\tTemperature\tTimestamp\n");

    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%.2f\t%s", data[i].id, data[i].name, data[i].temperature, ctime(&data[i].timestamp));
    }
}

int main() {
    struct temperature_data data[MAX_TEMPERATURES];
    int count = 0;

    while (1) {
        printf("1. Add Temperature Data\n2. Display Temperature Data\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                double temp;
                printf("Enter temperature: ");
                scanf("%lf", &temp);
                add_temperature_data(data, count, temp);
                break;
            case 2:
                display_temperature_data(data, count);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}