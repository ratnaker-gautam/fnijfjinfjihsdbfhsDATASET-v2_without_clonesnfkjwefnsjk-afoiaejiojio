//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    time_t appointmentTime;
    int appointmentDuration;
} Appointment;

void addAppointment(Appointment* appointments, int numAppointments, char* name, time_t appointmentTime, int appointmentDuration) {
    if (numAppointments >= MAX_APPOINTMENTS) {
        printf("Sorry, no more appointments can be added.\n");
        return;
    }
    strcpy(appointments[numAppointments].name, name);
    appointments[numAppointments].appointmentTime = appointmentTime;
    appointments[numAppointments].appointmentDuration = appointmentDuration;
    numAppointments++;
}

void printAppointments(Appointment* appointments, int numAppointments) {
    if (numAppointments == 0) {
        printf("No appointments scheduled.\n");
        return;
    }
    printf("Appointments:\n");
    for (int i = 0; i < numAppointments; i++) {
        time_t now = time(NULL);
        if (difftime(appointments[i].appointmentTime, now) > 0) {
            printf("%s at %s (duration %d minutes)\n", appointments[i].name, ctime(&appointments[i].appointmentTime), appointments[i].appointmentDuration);
        } else {
            printf("%s (expired)\n", appointments[i].name);
        }
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int numAppointments = 0;

    addAppointment(appointments, numAppointments, "John Smith", 1636746400, 60);
    addAppointment(appointments, numAppointments, "Jane Doe", 1636746600, 30);

    printAppointments(appointments, numAppointments);

    return 0;
}