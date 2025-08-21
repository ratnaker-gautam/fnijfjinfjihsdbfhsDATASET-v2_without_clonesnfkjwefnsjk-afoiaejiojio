//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct appointment {
    char name[50];
    char date[11];
    char time[6];
    int duration;
} appointment;

// Define the global array of appointments
appointment appointments[MAX_APPOINTMENTS];

// Define the global index of the next available appointment
int next_appointment_index = 0;

// Function to add an appointment
void add_appointment(char *name, char *date, char *time, int duration) {
    // Check if the array of appointments is full
    if (next_appointment_index >= MAX_APPOINTMENTS) {
        printf("Error: The array of appointments is full.\n");
        return;
    }

    // Copy the appointment details into the array
    strcpy(appointments[next_appointment_index].name, name);
    strcpy(appointments[next_appointment_index].date, date);
    strcpy(appointments[next_appointment_index].time, time);
    appointments[next_appointment_index].duration = duration;

    // Increment the index of the next available appointment
    next_appointment_index++;
}

// Function to print the appointments
void print_appointments() {
    // Iterate over the array of appointments
    for (int i = 0; i < next_appointment_index; i++) {
        // Print the appointment details
        printf("%s %s %s %d\n", appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].duration);
    }
}

// Main function
int main() {
    // Add some appointments
    add_appointment("John Doe", "2023-03-08", "10:00", 60);
    add_appointment("Jane Doe", "2023-03-09", "11:00", 30);
    add_appointment("Tom Smith", "2023-03-10", "12:00", 45);

    // Print the appointments
    print_appointments();

    return 0;
}