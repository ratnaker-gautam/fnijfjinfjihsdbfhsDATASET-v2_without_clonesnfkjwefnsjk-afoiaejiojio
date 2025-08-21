//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 10
#define MAX_APPOINTMENT_NAME 50
#define MAX_APPOINTMENT_TIME 10

typedef struct appointment {
    char name[MAX_APPOINTMENT_NAME];
    char time[MAX_APPOINTMENT_TIME];
} appointment;

void schedule_appointment(appointment appointments[], int appointments_size, const char* name, const char* time) {
    if (appointments_size == MAX_APPOINTMENTS) {
        printf("No more appointments available\n");
        return;
    }

    strncpy(appointments[appointments_size].name, name, MAX_APPOINTMENT_NAME);
    strncpy(appointments[appointments_size].time, time, MAX_APPOINTMENT_TIME);
    appointments_size++;
}

void display_appointments(appointment appointments[], int appointments_size) {
    for (int i = 0; i < appointments_size; i++) {
        printf("Name: %s, Time: %s\n", appointments[i].name, appointments[i].time);
    }
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int appointments_size = 0;

    while (1) {
        printf("Enter appointment name (enter to quit): ");
        char name[MAX_APPOINTMENT_NAME];
        fgets(name, MAX_APPOINTMENT_NAME, stdin);

        if (strcmp(name, "") == 0) {
            break;
        }

        printf("Enter appointment time (enter to quit): ");
        char time[MAX_APPOINTMENT_TIME];
        fgets(time, MAX_APPOINTMENT_TIME, stdin);

        if (strcmp(time, "") == 0) {
            continue;
        }

        schedule_appointment(appointments, appointments_size, name, time);
    }

    display_appointments(appointments, appointments_size);

    return 0;
}