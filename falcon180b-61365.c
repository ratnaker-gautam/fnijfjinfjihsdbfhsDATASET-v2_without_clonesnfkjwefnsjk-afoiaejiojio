//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_TEMPERATURES 100

struct temperature {
    char name[20];
    double value;
    time_t timestamp;
};

void add_temperature(struct temperature* temperatures, int count, char* name, double value) {
    if (count >= MAX_TEMPERATURES) {
        printf("Sorry, I cannot add more temperatures!\n");
        return;
    }

    strcpy(temperatures[count].name, name);
    temperatures[count].value = value;
    temperatures[count].timestamp = time(NULL);
    printf("Temperature added successfully!\n");
}

void display_temperatures(struct temperature* temperatures, int count) {
    printf("Name\tValue\tTimestamp\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%.2f\t%s", temperatures[i].name, temperatures[i].value, ctime(&temperatures[i].timestamp));
    }
}

int main(void) {
    struct temperature temperatures[MAX_TEMPERATURES];
    int count = 0;

    printf("Welcome to the Happy Temperature Monitor!\n");

    while (1) {
        printf("\n");
        printf("1. Add temperature\n");
        printf("2. Display temperatures\n");
        printf("3. Exit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter name of temperature: ");
            char name[20];
            scanf("%s", name);

            printf("Enter temperature value: ");
            double value;
            scanf("%lf", &value);

            add_temperature(temperatures, count, name, value);
            break;

        case 2:
            if (count == 0) {
                printf("No temperatures to display!\n");
            } else {
                display_temperatures(temperatures, count);
            }
            break;

        case 3:
            printf("Thank you for using the Happy Temperature Monitor!\n");
            exit(0);

        default:
            printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}