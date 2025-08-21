//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct {
    char *name;
    char *date;
    char *time;
    char *location;
    char *description;
} Appointment;

// Create an array of appointments
Appointment appointments[MAX_APPOINTMENTS];

// Get the current number of appointments
int get_num_appointments() {
    return sizeof(appointments) / sizeof(Appointment);
}

// Add an appointment to the array
void add_appointment(Appointment appointment) {
    // Check if the array is full
    if (get_num_appointments() >= MAX_APPOINTMENTS) {
        printf("Error: The array of appointments is full.\n");
        return;
    }

    // Copy the appointment to the array
    appointments[get_num_appointments()] = appointment;
}

// Print the appointments in the array
void print_appointments() {
    for (int i = 0; i < get_num_appointments(); i++) {
        printf("Appointment %d:\n", i + 1);
        printf("  Name: %s\n", appointments[i].name);
        printf("  Date: %s\n", appointments[i].date);
        printf("  Time: %s\n", appointments[i].time);
        printf("  Location: %s\n", appointments[i].location);
        printf("  Description: %s\n", appointments[i].description);
        printf("\n");
    }
}

// Free the memory allocated for the appointments
void free_appointments() {
    for (int i = 0; i < get_num_appointments(); i++) {
        free(appointments[i].name);
        free(appointments[i].date);
        free(appointments[i].time);
        free(appointments[i].location);
        free(appointments[i].description);
    }
}

// The main function
int main() {
    // Create some appointments
    Appointment appointment1 = {
        .name = "John Doe",
        .date = "2023-03-08",
        .time = "10:00 AM",
        .location = "123 Main Street",
        .description = "Meeting with a client"
    };

    Appointment appointment2 = {
        .name = "Jane Doe",
        .date = "2023-03-15",
        .time = "2:00 PM",
        .location = "456 Elm Street",
        .description = "Doctor's appointment"
    };

    // Add the appointments to the array
    add_appointment(appointment1);
    add_appointment(appointment2);

    // Print the appointments
    print_appointments();

    // Free the memory allocated for the appointments
    free_appointments();

    return 0;
}