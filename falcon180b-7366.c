//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_LENGTH 80

typedef struct {
    char name[MAX_APPOINTMENT_LENGTH];
    char date[MAX_APPOINTMENT_LENGTH];
    char time[MAX_APPOINTMENT_LENGTH];
} appointment;

int num_appointments = 0;
appointment appointments[MAX_APPOINTMENTS];

void add_appointment() {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Sorry, no more appointments can be added.\n");
        return;
    }

    printf("Enter the name: ");
    scanf("%s", appointments[num_appointments].name);

    printf("Enter the date (dd/mm/yyyy): ");
    scanf("%s", appointments[num_appointments].date);

    printf("Enter the time (hh:mm AM/PM): ");
    scanf("%s", appointments[num_appointments].time);

    num_appointments++;
    printf("Appointment added successfully.\n");
}

void view_appointments() {
    if (num_appointments == 0) {
        printf("No appointments found.\n");
        return;
    }

    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%d. %s on %s at %s\n", i + 1, appointments[i].name, appointments[i].date, appointments[i].time);
    }
}

void search_appointments(char *name) {
    int found = 0;

    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            printf("Appointment found:\n");
            printf("Name: %s\n", appointments[i].name);
            printf("Date: %s\n", appointments[i].date);
            printf("Time: %s\n", appointments[i].time);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No appointment found for %s.\n", name);
    }
}

int main() {
    int choice;

    do {
        printf("Appointment Scheduler\n");
        printf("1. Add appointment\n");
        printf("2. View appointments\n");
        printf("3. Search appointment\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_appointment();
            break;
        case 2:
            view_appointments();
            break;
        case 3:
            char name[MAX_APPOINTMENT_LENGTH];
            printf("Enter the name to search: ");
            scanf("%s", name);
            search_appointments(name);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}