//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: peaceful
// Unique C Appointment Scheduler Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 10

// Structure to store appointment information
typedef struct {
    char name[50];
    int time;
} Appointment;

// Function to add a new appointment
void addAppointment(Appointment *appointments, int *numAppointments, char *name, int time) {
    // Check if the appointment list is full
    if (*numAppointments == MAX_APPOINTMENTS) {
        printf("Appointment list is full.\n");
        return;
    }

    // Add the appointment to the list
    strcpy(appointments[*numAppointments].name, name);
    appointments[*numAppointments].time = time;
    *numAppointments += 1;
}

// Function to delete an appointment
void deleteAppointment(Appointment *appointments, int *numAppointments, char *name) {
    // Find the index of the appointment to delete
    int index = 0;
    while (index < *numAppointments && strcmp(appointments[index].name, name) != 0) {
        index++;
    }

    // Check if the appointment was found
    if (index == *numAppointments) {
        printf("Appointment not found.\n");
        return;
    }

    // Delete the appointment
    for (int i = index; i < *numAppointments - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    *numAppointments -= 1;
}

// Function to display the appointment schedule
void displaySchedule(Appointment *appointments, int numAppointments) {
    // Print the appointment schedule
    printf("Appointment Schedule:\n");
    for (int i = 0; i < numAppointments; i++) {
        printf("%s: %d\n", appointments[i].name, appointments[i].time);
    }
}

int main() {
    // Initialize the appointment list
    Appointment appointments[MAX_APPOINTMENTS];
    int numAppointments = 0;

    // Add appointments
    addAppointment(appointments, &numAppointments, "John", 10);
    addAppointment(appointments, &numAppointments, "Jane", 12);
    addAppointment(appointments, &numAppointments, "Bob", 14);
    addAppointment(appointments, &numAppointments, "Alice", 16);

    // Delete an appointment
    deleteAppointment(appointments, &numAppointments, "Jane");

    // Display the appointment schedule
    displaySchedule(appointments, numAppointments);

    return 0;
}