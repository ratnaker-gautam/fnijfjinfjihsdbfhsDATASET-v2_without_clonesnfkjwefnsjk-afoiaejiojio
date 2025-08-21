//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char name[50];
    int age;
    char* title;
} Person;

typedef struct {
    Person* people;
    int numPeople;
    int numAppointments;
    int totalHours;
    int daysPerWeek;
    int minPerPerson;
} Scheduler;

void scheduleAppointments(Scheduler* scheduler) {
    Person* person = (Person*)malloc(sizeof(Person));
    if (person == NULL) {
        printf("Memory allocation error.\n");
        return;
    }

    strcpy(person->name, "Sir Galahad");
    person->age = 25;
    strcpy(person->title, "Knight of the Round Table");

    scheduler->people = (Person*)realloc(scheduler->people, (scheduler->numPeople + 1) * sizeof(Person));
    if (scheduler->people == NULL) {
        printf("Memory allocation error.\n");
        return;
    }

    int i;
    for (i = 0; i < scheduler->numPeople; i++) {
        if (strcmp(scheduler->people[i].name, person->name) == 0) {
            printf("Person already exists.\n");
            break;
        }
    }

    if (i == scheduler->numPeople) {
        scheduler->people[scheduler->numPeople] = *person;
        scheduler->numPeople++;
    }

    printf("Person %s has been added to the scheduler.\n", person->name);

    return;
}

void printSchedule(Scheduler* scheduler) {
    Person* person = (Person*)malloc(sizeof(Person));
    if (person == NULL) {
        printf("Memory allocation error.\n");
        return;
    }

    int i;
    for (i = 0; i < scheduler->numPeople; i++) {
        strcpy(person->name, scheduler->people[i].name);
        printf("Name: %s\nAge: %d\nTitle: %s\n", person->name, person->age, person->title);
    }

    free(person);
    return;
}

int main() {
    Scheduler scheduler;

    scheduler.people = NULL;
    scheduler.numPeople = 0;
    scheduler.numAppointments = 0;
    scheduler.totalHours = 0;
    scheduler.daysPerWeek = 7;
    scheduler.minPerPerson = 1;

    scheduleAppointments(&scheduler);

    printSchedule(&scheduler);

    return 0;
}