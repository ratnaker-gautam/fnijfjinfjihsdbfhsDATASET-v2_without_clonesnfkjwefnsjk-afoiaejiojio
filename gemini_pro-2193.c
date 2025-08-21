//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct appointment {
    char name[50];
    char description[100];
    int day;
    int month;
    int year;
    int hour;
    int minute;
} appointment_t;

// Define the array of appointments
appointment_t appointments[MAX_APPOINTMENTS];

// Define the current number of appointments
int num_appointments = 0;

// Function to add an appointment
void add_appointment(char *name, char *description, int day, int month, int year, int hour, int minute) {
    // Check if the array of appointments is full
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: The array of appointments is full.\n");
        return;
    }

    // Get the index of the next available appointment
    int index = num_appointments++;

    // Copy the appointment data into the array
    strcpy(appointments[index].name, name);
    strcpy(appointments[index].description, description);
    appointments[index].day = day;
    appointments[index].month = month;
    appointments[index].year = year;
    appointments[index].hour = hour;
    appointments[index].minute = minute;
}

// Function to print the appointments
void print_appointments() {
    // Iterate over the array of appointments
    for (int i = 0; i < num_appointments; i++) {
        // Print the appointment data
        printf("Appointment %d:\n", i + 1);
        printf("Name: %s\n", appointments[i].name);
        printf("Description: %s\n", appointments[i].description);
        printf("Date: %d/%d/%d\n", appointments[i].day, appointments[i].month, appointments[i].year);
        printf("Time: %d:%d\n\n", appointments[i].hour, appointments[i].minute);
    }
}

// Function to search for an appointment
int search_appointment(char *name) {
    // Iterate over the array of appointments
    for (int i = 0; i < num_appointments; i++) {
        // Check if the appointment name matches the search term
        if (strcmp(appointments[i].name, name) == 0) {
            // Return the index of the appointment
            return i;
        }
    }

    // Return -1 if the appointment was not found
    return -1;
}

// Function to delete an appointment
void delete_appointment(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_appointments) {
        printf("Error: The index is invalid.\n");
        return;
    }

    // Shift the appointments after the deleted appointment to the left
    for (int i = index + 1; i < num_appointments; i++) {
        appointments[i - 1] = appointments[i];
    }

    // Decrement the number of appointments
    num_appointments--;
}

// Main function
int main() {
    // Add some appointments to the array
    add_appointment("John Doe", "Doctor's appointment", 1, 1, 2023, 9, 0);
    add_appointment("Jane Doe", "Dentist appointment", 5, 1, 2023, 10, 30);
    add_appointment("John Smith", "Haircut appointment", 10, 1, 2023, 12, 0);

    // Print the appointments
    print_appointments();

    // Search for an appointment
    int index = search_appointment("John Doe");
    if (index != -1) {
        printf("Found appointment for John Doe at index %d.\n", index);
    } else {
        printf("Appointment for John Doe not found.\n");
    }

    // Delete the appointment
    delete_appointment(index);

    // Print the appointments
    print_appointments();

    return 0;
}