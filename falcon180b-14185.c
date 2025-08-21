//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_LENGTH 50

typedef struct {
    char name[MAX_APPOINTMENT_LENGTH];
    time_t start_time;
    time_t end_time;
} appointment;

void add_appointment(appointment* appointments, int num_appointments, char* name, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more appointments.\n");
        return;
    }

    strcpy(appointments[num_appointments].name, name);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;

    num_appointments++;
}

void print_appointments(appointment* appointments, int num_appointments) {
    printf("Appointments:\n");

    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s to %s\n", appointments[i].name, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
    }
}

void delete_appointment(appointment* appointments, int num_appointments, int index) {
    if (index >= num_appointments || index < 0) {
        printf("Error: Invalid appointment index.\n");
        return;
    }

    for (int i = index; i < num_appointments - 1; i++) {
        strcpy(appointments[i].name, appointments[i+1].name);
        appointments[i].start_time = appointments[i+1].start_time;
        appointments[i].end_time = appointments[i+1].end_time;
    }

    num_appointments--;
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Meeting with boss", 1609459200, 1609462800);
    add_appointment(appointments, num_appointments, "Lunch with friends", 1609466400, 1609469600);

    print_appointments(appointments, num_appointments);

    delete_appointment(appointments, num_appointments, 1);

    print_appointments(appointments, num_appointments);

    return 0;
}