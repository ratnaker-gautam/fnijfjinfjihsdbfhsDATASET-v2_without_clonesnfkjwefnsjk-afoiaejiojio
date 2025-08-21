//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PEOPLE 100
#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
} Person;

typedef struct {
    int start_time;
    int end_time;
    Person *person;
} Appointment;

Person people[MAX_PEOPLE];
int num_people = 0;
Appointment appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_person(char *name) {
    Person *person = &people[num_people];
    strcpy(person->name, name);
    person->id = num_people;
    num_people++;
}

int find_person_id(char *name) {
    for (int i = 0; i < num_people; i++) {
        if (strcmp(people[i].name, name) == 0) {
            return people[i].id;
        }
    }
    return -1;
}

void add_appointment(int start_time, int end_time, char *name) {
    Appointment *appointment = &appointments[num_appointments];
    appointment->start_time = start_time;
    appointment->end_time = end_time;
    appointment->person = &people[find_person_id(name)];
    num_appointments++;
}

void print_appointments() {
    for (int i = 0; i < num_appointments; i++) {
        printf("%s: %d - %d\n", appointments[i].person->name, appointments[i].start_time, appointments[i].end_time);
    }
}

int main() {
    // Add people
    add_person("Alice");
    add_person("Bob");
    add_person("Charlie");

    // Add appointments
    add_appointment(100, 200, "Alice");
    add_appointment(150, 250, "Bob");
    add_appointment(200, 300, "Charlie");

    // Print appointments
    print_appointments();

    return 0;
}