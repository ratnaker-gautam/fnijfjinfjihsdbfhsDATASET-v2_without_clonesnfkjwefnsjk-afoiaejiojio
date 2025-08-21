//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char time[20];
} appointment;

int main() {
    // Initialize the appointment array
    appointment appointments[100];
    int numAppointments = 0;

    // Load the appointment data from a file
    FILE *file = fopen("appointments.txt", "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    while (!feof(file)) {
        appointment appointment;
        fscanf(file, "%s %s\n", appointment.name, appointment.time);
        appointments[numAppointments++] = appointment;
    }

    fclose(file);

    // Print the appointment schedule
    printf("Appointments:\n");
    for (int i = 0; i < numAppointments; i++) {
        printf("%s at %s\n", appointments[i].name, appointments[i].time);
    }

    // Get the current time
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    // Print the current time
    printf("Current time: %s\n", asctime(tm));

    // Find the next appointment
    int nextAppointmentIndex = -1;
    for (int i = 0; i < numAppointments; i++) {
        if (strcmp(appointments[i].time, asctime(tm)) > 0) {
            nextAppointmentIndex = i;
            break;
        }
    }

    // Print the next appointment
    if (nextAppointmentIndex != -1) {
        printf("Next appointment: %s at %s\n", appointments[nextAppointmentIndex].name, appointments[nextAppointmentIndex].time);
    } else {
        printf("No more appointments today.\n");
    }

    return 0;
}