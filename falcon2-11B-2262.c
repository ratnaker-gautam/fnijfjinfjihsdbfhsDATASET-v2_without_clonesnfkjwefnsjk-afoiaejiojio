//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_APPOINTMENT_LEN 100

struct Appointment {
    char name[MAX_NAME_LEN];
    char description[MAX_APPOINTMENT_LEN];
    int duration;
    struct Appointment *next;
};

struct Appointment *createAppointment(char name[], char description[], int duration) {
    struct Appointment *newAppointment = (struct Appointment*)malloc(sizeof(struct Appointment));
    if (newAppointment == NULL) {
        fprintf(stderr, "Failed to allocate memory for appointment\n");
        exit(1);
    }

    strncpy(newAppointment->name, name, MAX_NAME_LEN);
    strncpy(newAppointment->description, description, MAX_APPOINTMENT_LEN);
    newAppointment->duration = duration;
    newAppointment->next = NULL;

    return newAppointment;
}

void printAppointments(struct Appointment *appointments) {
    struct Appointment *current = appointments;
    while (current!= NULL) {
        printf("%s - %s (Duration: %d)\n", current->name, current->description, current->duration);
        current = current->next;
    }
}

int main() {
    struct Appointment *appointments = NULL;

    struct Appointment *newAppointment1 = createAppointment("John Doe", "Meeting with Client", 60);
    struct Appointment *newAppointment2 = createAppointment("Jane Smith", "Phone Call", 10);

    newAppointment1->next = newAppointment2;
    appointments = newAppointment1;

    printAppointments(appointments);

    return 0;
}