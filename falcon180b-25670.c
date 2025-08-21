//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int date;
    int time;
} appointment;

void addAppointment(appointment* appointments, int numAppointments, char* name, int date, int time) {
    if (numAppointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more appointments.\n");
        return;
    }

    strcpy(appointments[numAppointments].name, name);
    appointments[numAppointments].date = date;
    appointments[numAppointments].time = time;

    numAppointments++;
}

void displayAppointments(appointment* appointments, int numAppointments) {
    if (numAppointments == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("Appointments:\n");
    for (int i = 0; i < numAppointments; i++) {
        printf("%s - %04d/%02d/%02d %02d:%02d\n", appointments[i].name, appointments[i].date, appointments[i].date/100+1, appointments[i].date%100, appointments[i].time/100, appointments[i].time%100);
    }
}

void removeAppointment(appointment* appointments, int* numAppointments, char* name) {
    int found = 0;
    for (int i = 0; i < *numAppointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            memmove(&appointments[i], &appointments[i+1], (*numAppointments-i-1)*sizeof(appointment));
            (*numAppointments)--;
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error: Appointment not found.\n");
    }
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int numAppointments = 0;

    addAppointment(appointments, numAppointments, "Doctor's appointment", 20220101, 1400);
    addAppointment(appointments, numAppointments, "Haircut", 20220105, 1000);
    displayAppointments(appointments, numAppointments);

    removeAppointment(appointments, &numAppointments, "Doctor's appointment");
    displayAppointments(appointments, numAppointments);

    return 0;
}