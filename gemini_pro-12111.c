//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments that can be scheduled.
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment.
typedef struct Appointment {
    char name[50];
    char time[20];
    char date[20];
} Appointment;

// Create an array of appointments.
Appointment appointments[MAX_APPOINTMENTS];

// Initialize the number of appointments to zero.
int numAppointments = 0;

// Function to add a new appointment to the array.
void addAppointment(char *name, char *time, char *date) {
    // Check if the array is full.
    if (numAppointments == MAX_APPOINTMENTS) {
        printf("Error: The appointment array is full.\n");
        return;
    }

    // Copy the appointment details into the array.
    strcpy(appointments[numAppointments].name, name);
    strcpy(appointments[numAppointments].time, time);
    strcpy(appointments[numAppointments].date, date);

    // Increment the number of appointments.
    numAppointments++;
}

// Function to print the appointments in the array.
void printAppointments() {
    // Loop through the array and print each appointment.
    for (int i = 0; i < numAppointments; i++) {
        printf("%s: %s on %s\n", appointments[i].name, appointments[i].time, appointments[i].date);
    }
}

// Main function.
int main() {
    // Add some appointments to the array.
    addAppointment("John Smith", "10:00 AM", "2023-03-08");
    addAppointment("Jane Doe", "11:00 AM", "2023-03-08");
    addAppointment("Bill Jones", "12:00 PM", "2023-03-08");

    // Print the appointments in the array.
    printAppointments();

    return 0;
}