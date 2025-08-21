//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_APPOINTMENTS 100

typedef struct appointment {
    char name[50];
    char date[20];
    char time[20];
    char description[200];
} appointment_t;

appointment_t appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_appointment(char *name, char *date, char *time, char *description) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }

    strcpy(appointments[num_appointments].name, name);
    strcpy(appointments[num_appointments].date, date);
    strcpy(appointments[num_appointments].time, time);
    strcpy(appointments[num_appointments].description, description);

    num_appointments++;
}

void print_appointments() {
    for (int i = 0; i < num_appointments; i++) {
        printf("%s %s %s %s\n", appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].description);
    }
}

void delete_appointment(char *name) {
    int index = -1;

    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Appointment not found.\n");
        return;
    }

    for (int i = index; i < num_appointments - 1; i++) {
        appointments[i] = appointments[i + 1];
    }

    num_appointments--;
}

int main() {
    add_appointment("John Doe", "2023-03-08", "10:00 AM", "Meeting with client");
    add_appointment("Jane Smith", "2023-03-10", "11:00 AM", "Conference call");
    add_appointment("Bob Jones", "2023-03-12", "12:00 PM", "Lunch with team");

    print_appointments();

    delete_appointment("Jane Smith");

    print_appointments();

    return 0;
}