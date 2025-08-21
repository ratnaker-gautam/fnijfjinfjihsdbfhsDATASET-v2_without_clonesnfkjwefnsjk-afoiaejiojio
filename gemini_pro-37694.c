//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct Appointment {
    char *name;
    char *time;
    char *location;
} Appointment;

void addAppointment(Appointment *appointments, int *numAppointments, char *name, char *time, char *location) {
    if (*numAppointments >= MAX_APPOINTMENTS) {
        printf("Error: Too many appointments. Cannot add new appointment.\n");
        return;
    }

    Appointment newAppointment;
    newAppointment.name = strdup(name);
    newAppointment.time = strdup(time);
    newAppointment.location = strdup(location);

    appointments[*numAppointments] = newAppointment;
    (*numAppointments)++;
}

void printAppointments(Appointment *appointments, int numAppointments) {
    printf("Upcoming appointments:\n");
    for (int i = 0; i < numAppointments; i++) {
        printf("%s at %s in %s\n", appointments[i].name, appointments[i].time, appointments[i].location);
    }
}

void freeAppointments(Appointment *appointments, int numAppointments) {
    for (int i = 0; i < numAppointments; i++) {
        free(appointments[i].name);
        free(appointments[i].time);
        free(appointments[i].location);
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int numAppointments = 0;

    addAppointment(appointments, &numAppointments, "John", "9:00 AM", "Starbucks");
    addAppointment(appointments, &numAppointments, "Mary", "10:00 AM", "Library");
    addAppointment(appointments, &numAppointments, "Bob", "11:00 AM", "Gym");

    printAppointments(appointments, numAppointments);

    freeAppointments(appointments, numAppointments);

    return 0;
}