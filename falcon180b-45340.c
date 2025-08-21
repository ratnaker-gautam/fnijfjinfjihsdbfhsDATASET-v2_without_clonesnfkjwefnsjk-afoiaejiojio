//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 1000
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int date;
    int time;
} appointment;

void add_appointment(appointment* appointments, int num_appointments, char* name, int date, int time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more appointments.\n");
        return;
    }

    strcpy(appointments[num_appointments].name, name);
    appointments[num_appointments].date = date;
    appointments[num_appointments].time = time;

    num_appointments++;
}

void delete_appointment(appointment* appointments, int num_appointments, int index) {
    if (index >= num_appointments) {
        printf("Error: Invalid appointment index.\n");
        return;
    }

    num_appointments--;
    for (int i = index; i < num_appointments; i++) {
        strcpy(appointments[i].name, appointments[i+1].name);
        appointments[i].date = appointments[i+1].date;
        appointments[i].time = appointments[i+1].time;
    }
}

void view_appointments(appointment* appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %d/%d %d:%02d\n", appointments[i].name, appointments[i].date, appointments[i].date, appointments[i].time/60, appointments[i].time%60);
    }
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "John Doe", 1, 9);
    add_appointment(appointments, num_appointments, "Jane Smith", 2, 15);

    view_appointments(appointments, num_appointments);

    delete_appointment(appointments, num_appointments, 0);

    view_appointments(appointments, num_appointments);

    return 0;
}