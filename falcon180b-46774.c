//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *name;
    int age;
    int year;
} Person;

void travel_to_time(int year) {
    printf("Traveling to the year %d...\n", year);
    fflush(stdout);
    sleep(1);
}

void meet_person(Person *person) {
    printf("You meet %s, who is %d years old in the year %d.\n", person->name, person->age, person->year);
}

int main() {
    srand(time(NULL));
    int num_people = rand() % 10 + 1;
    Person *people = malloc(sizeof(Person) * num_people);
    for (int i = 0; i < num_people; i++) {
        people[i].name = malloc(sizeof(char) * 20);
        sprintf(people[i].name, "Person %d", i + 1);
        people[i].age = rand() % 100;
        people[i].year = rand() % 100 + 1900;
    }
    int current_year = 2022;
    printf("Welcome to the Time Travel Simulator!\n");
    printf("It is currently the year %d.\n", current_year);
    fflush(stdout);
    sleep(1);
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Travel to a different year\n");
        printf("2. Meet someone from a different time\n");
        printf("3. Quit\n");
        scanf("%d", &current_year);
        switch (current_year) {
            case 2022:
                printf("You are already in the year %d.\n", current_year);
                break;
            default:
                printf("Traveling to the year %d...\n", current_year);
                fflush(stdout);
                sleep(1);
                break;
        }
        if (current_year < 1900 || current_year > 2100) {
            printf("Invalid year.\n");
            fflush(stdout);
            sleep(1);
        }
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Traveling to the year %d...\n", current_year);
                fflush(stdout);
                sleep(1);
                break;
            case 2:
                int person_index = rand() % num_people;
                meet_person(&people[person_index]);
                break;
            case 3:
                printf("Exiting program...\n");
                fflush(stdout);
                sleep(1);
                exit(0);
            default:
                printf("Invalid choice.\n");
                fflush(stdout);
                sleep(1);
        }
    }
    return 0;
}