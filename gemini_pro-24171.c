//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments that can be scheduled
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct {
    char name[50];  // Name of the person who scheduled the appointment
    char time[20];  // Time of the appointment
    char date[20];  // Date of the appointment
} Appointment;

// Declare an array of appointments
Appointment appointments[MAX_APPOINTMENTS];

// Declare the current number of appointments
int numAppointments = 0;

// Function to add an appointment to the schedule
void addAppointment(char *name, char *time, char *date) {
    // Check if the maximum number of appointments has been reached
    if (numAppointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }

    // Copy the appointment details into the array
    strcpy(appointments[numAppointments].name, name);
    strcpy(appointments[numAppointments].time, time);
    strcpy(appointments[numAppointments].date, date);

    // Increment the number of appointments
    numAppointments++;
}

// Function to print the schedule
void printSchedule() {
    // Print the header
    printf("Appointments:\n");
    printf("-----------------------------------------------------\n");
    printf("| Name | Time | Date |\n");
    printf("-----------------------------------------------------\n");

    // Print each appointment
    for (int i = 0; i < numAppointments; i++) {
        printf("| %s | %s | %s |\n", appointments[i].name, appointments[i].time, appointments[i].date);
    }

    // Print the footer
    printf("-----------------------------------------------------\n");
}

// Main function
int main() {
    // Add some sample appointments to the schedule
    addAppointment("John Smith", "10:00 AM", "2023-03-08");
    addAppointment("Mary Johnson", "11:00 AM", "2023-03-08");
    addAppointment("Bob Brown", "12:00 PM", "2023-03-08");

    // Print the schedule
    printSchedule();

    return 0;
}