//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_TIME_LENGTH 10
#define MAX_APPOINTMENTS 10

struct appointment {
    char name[MAX_NAME_LENGTH];
    char time[MAX_TIME_LENGTH];
    struct appointment *next;
};

struct appointment *appointments;

void schedule_appointment(char name[], char time[]) {
    struct appointment *new_appointment = malloc(sizeof(struct appointment));
    if (new_appointment == NULL) {
        perror("Failed to allocate memory for appointment");
        exit(EXIT_FAILURE);
    }
    strncpy(new_appointment->name, name, MAX_NAME_LENGTH);
    strncpy(new_appointment->time, time, MAX_TIME_LENGTH);
    new_appointment->next = NULL;

    if (appointments == NULL) {
        appointments = new_appointment;
    } else {
        struct appointment *current = appointments;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_appointment;
    }
}

void display_appointments() {
    struct appointment *current = appointments;
    while (current!= NULL) {
        printf("Name: %s, Time: %s\n", current->name, current->time);
        current = current->next;
    }
}

int main() {
    appointments = NULL;
    struct appointment *current = appointments;
    struct appointment *prev = NULL;

    while (1) {
        printf("Enter name (type 'quit' to exit): ");
        char name[MAX_NAME_LENGTH];
        fgets(name, MAX_NAME_LENGTH, stdin);
        if (strcmp(name, "quit") == 0) {
            break;
        }
        printf("Enter time (HH:MM:SS): ");
        char time[MAX_TIME_LENGTH];
        fgets(time, MAX_TIME_LENGTH, stdin);

        struct appointment *new_appointment = malloc(sizeof(struct appointment));
        if (new_appointment == NULL) {
            perror("Failed to allocate memory for appointment");
            exit(EXIT_FAILURE);
        }
        strncpy(new_appointment->name, name, MAX_NAME_LENGTH);
        strncpy(new_appointment->time, time, MAX_TIME_LENGTH);
        new_appointment->next = NULL;

        if (appointments == NULL) {
            appointments = new_appointment;
        } else {
            struct appointment *current = appointments;
            while (current->next!= NULL) {
                current = current->next;
            }
            current->next = new_appointment;
        }

        current = appointments;
        while (current->next!= NULL) {
            prev = current;
            current = current->next;
        }
        prev->next = NULL;
    }

    display_appointments();
    return 0;
}