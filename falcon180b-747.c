//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50

struct appointment {
    char name[MAX_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
    int duration;
    int status;
};

void add_appointment(struct appointment *appointments, int num_appointments, char *name, time_t start_time, time_t end_time, int duration) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more than %d appointments.\n", MAX_APPOINTMENTS);
        return;
    }

    struct appointment appointment;
    strncpy(appointment.name, name, MAX_NAME_LENGTH);
    appointment.start_time = start_time;
    appointment.end_time = end_time;
    appointment.duration = duration;
    appointment.status = 0;

    for (int i = 0; i < num_appointments; i++) {
        if (appointments[i].status == 0) {
            appointments[i] = appointment;
            return;
        }
    }

    appointments[num_appointments] = appointment;
    num_appointments++;
}

void display_appointments(struct appointment *appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s: %s - %s (%d minutes)\n", appointments[i].name, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time), appointments[i].duration);
    }
}

void remove_appointment(struct appointment *appointments, int num_appointments, char *name) {
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            appointments[i].status = 1;
            return;
        }
    }

    printf("Error: Appointment not found.\n");
}

int main() {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Meeting with boss", 1623846400, 1623850000, 60);
    add_appointment(appointments, num_appointments, "Lunch with colleagues", 1623853600, 1623857200, 60);

    display_appointments(appointments, num_appointments);

    remove_appointment(appointments, num_appointments, "Meeting with boss");

    display_appointments(appointments, num_appointments);

    return 0;
}