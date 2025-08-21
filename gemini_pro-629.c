//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct {
    char name[50];
    char date[20];
    char time[20];
    char description[100];
} Appointment;

// Define the array of appointments
Appointment appointments[MAX_APPOINTMENTS];

// Define the current number of appointments
int num_appointments = 0;

// Function to add an appointment
void add_appointment(char *name, char *date, char *time, char *description) {
    // Check if the array of appointments is full
    if (num_appointments == MAX_APPOINTMENTS) {
        printf("Error: The array of appointments is full.\n");
        return;
    }

    // Copy the appointment details into the array
    strcpy(appointments[num_appointments].name, name);
    strcpy(appointments[num_appointments].date, date);
    strcpy(appointments[num_appointments].time, time);
    strcpy(appointments[num_appointments].description, description);

    // Increment the number of appointments
    num_appointments++;
}

// Function to delete an appointment
void delete_appointment(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_appointments) {
        printf("Error: The index is invalid.\n");
        return;
    }

    // Shift the appointments after the deleted appointment to the left
    for (int i = index; i < num_appointments - 1; i++) {
        appointments[i] = appointments[i + 1];
    }

    // Decrement the number of appointments
    num_appointments--;
}

// Function to print the appointments
void print_appointments() {
    // Loop through the appointments and print them
    for (int i = 0; i < num_appointments; i++) {
        printf("Appointment %d:\n", i + 1);
        printf("Name: %s\n", appointments[i].name);
        printf("Date: %s\n", appointments[i].date);
        printf("Time: %s\n", appointments[i].time);
        printf("Description: %s\n\n", appointments[i].description);
    }
}

// Function to get the index of an appointment by name
int get_appointment_index_by_name(char *name) {
    // Loop through the appointments and find the appointment with the given name
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            return i;
        }
    }

    // Return -1 if the appointment is not found
    return -1;
}

// Function to get the index of an appointment by date
int get_appointment_index_by_date(char *date) {
    // Loop through the appointments and find the appointment with the given date
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].date, date) == 0) {
            return i;
        }
    }

    // Return -1 if the appointment is not found
    return -1;
}

// Function to get the index of an appointment by time
int get_appointment_index_by_time(char *time) {
    // Loop through the appointments and find the appointment with the given time
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].time, time) == 0) {
            return i;
        }
    }

    // Return -1 if the appointment is not found
    return -1;
}

// Main function
int main() {
    // Add some appointments to the array
    add_appointment("John Doe", "2023-03-08", "10:00 AM", "Meeting with the boss");
    add_appointment("Jane Doe", "2023-03-09", "11:00 AM", "Meeting with the team");
    add_appointment("John Smith", "2023-03-10", "12:00 PM", "Lunch with the client");

    // Print the appointments
    print_appointments();

    // Delete an appointment by name
    delete_appointment(get_appointment_index_by_name("John Smith"));

    // Print the appointments again
    print_appointments();

    return 0;
}