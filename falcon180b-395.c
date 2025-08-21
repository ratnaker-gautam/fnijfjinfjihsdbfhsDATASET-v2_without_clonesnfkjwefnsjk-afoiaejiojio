//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVELERS 10

typedef struct {
    char name[20];
    int age;
    int time_travel_count;
} TimeTraveler;

TimeTraveler time_travelers[MAX_TIME_TRAVELERS];
int num_time_travelers = 0;

void add_time_traveler(char* name, int age) {
    if (num_time_travelers >= MAX_TIME_TRAVELERS) {
        printf("Sorry, we can't add more than %d time travelers.\n", MAX_TIME_TRAVELERS);
        return;
    }

    strcpy(time_travelers[num_time_travelers].name, name);
    time_travelers[num_time_travelers].age = age;
    time_travelers[num_time_travelers].time_travel_count = 0;

    num_time_travelers++;
}

void time_travel(int traveler_index, int destination_year) {
    if (destination_year < 1900 || destination_year > 2100) {
        printf("Invalid destination year.\n");
        return;
    }

    time_travelers[traveler_index].time_travel_count++;
    printf("%s has traveled to the year %d %d times.\n", time_travelers[traveler_index].name, destination_year, time_travelers[traveler_index].time_travel_count);
}

int main() {
    srand(time(NULL));
    int choice;

    do {
        printf("1. Add time traveler\n2. Time travel\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[20];
                int age;
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter age: ");
                scanf("%d", &age);
                add_time_traveler(name, age);
                break;
            case 2:
                int traveler_index, destination_year;
                printf("Enter time traveler index: ");
                scanf("%d", &traveler_index);
                printf("Enter destination year: ");
                scanf("%d", &destination_year);
                time_travel(traveler_index, destination_year);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}