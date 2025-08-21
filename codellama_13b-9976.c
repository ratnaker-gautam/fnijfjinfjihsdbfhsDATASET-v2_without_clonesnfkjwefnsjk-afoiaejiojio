//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: single-threaded
/*
 * appointment_scheduler.c
 *
 * A simple appointment scheduler program in a single-threaded style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store appointment details
typedef struct {
    char name[256];
    char date[256];
    char time[256];
    char duration[256];
} Appointment;

// Function to add a new appointment
void addAppointment(Appointment *appointment, char *name, char *date, char *time, char *duration) {
    strcpy(appointment->name, name);
    strcpy(appointment->date, date);
    strcpy(appointment->time, time);
    strcpy(appointment->duration, duration);
}

// Function to display all appointments
void displayAppointments(Appointment *appointments, int numAppointments) {
    int i;
    for (i = 0; i < numAppointments; i++) {
        printf("Appointment %d: %s (%s, %s, %s)\n", i, appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].duration);
    }
}

// Function to update an appointment
void updateAppointment(Appointment *appointment, char *name, char *date, char *time, char *duration) {
    strcpy(appointment->name, name);
    strcpy(appointment->date, date);
    strcpy(appointment->time, time);
    strcpy(appointment->duration, duration);
}

// Function to delete an appointment
void deleteAppointment(Appointment *appointments, int numAppointments, int index) {
    if (index < numAppointments) {
        for (int i = index; i < numAppointments - 1; i++) {
            appointments[i] = appointments[i + 1];
        }
    }
}

int main() {
    // Initialize appointments array
    Appointment appointments[100];
    int numAppointments = 0;

    // Add appointments
    addAppointment(&appointments[0], "Appointment 1", "2022-03-01", "10:00", "30 minutes");
    addAppointment(&appointments[1], "Appointment 2", "2022-03-01", "11:00", "60 minutes");
    addAppointment(&appointments[2], "Appointment 3", "2022-03-02", "12:00", "90 minutes");
    numAppointments = 3;

    // Display all appointments
    displayAppointments(appointments, numAppointments);

    // Update appointment
    updateAppointment(&appointments[0], "Appointment 1", "2022-03-01", "10:30", "60 minutes");

    // Delete appointment
    deleteAppointment(appointments, numAppointments, 1);
    numAppointments--;

    // Display all appointments again
    displayAppointments(appointments, numAppointments);

    return 0;
}