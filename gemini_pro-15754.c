//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments that can be scheduled
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
struct Appointment {
    char name[50];
    char description[100];
    int start_time;
    int end_time;
};

// Declare an array of appointments
struct Appointment appointments[MAX_APPOINTMENTS];

// Initialize the number of appointments to 0
int num_appointments = 0;

// Function to add an appointment to the schedule
void add_appointment(char *name, char *description, int start_time, int end_time) {
    // Check if the schedule is full
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("The schedule is full. No more appointments can be added.\n");
        return;
    }

    // Add the appointment to the schedule
    strcpy(appointments[num_appointments].name, name);
    strcpy(appointments[num_appointments].description, description);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;

    // Increment the number of appointments
    num_appointments++;
}

// Function to print the schedule
void print_schedule() {
    // Print the header
    printf("Appointment Schedule\n");
    printf("--------------------\n");

    // Print each appointment
    for (int i = 0; i < num_appointments; i++) {
        printf("%s\n", appointments[i].name);
        printf("%s\n", appointments[i].description);
        printf("%d:%02d - %d:%02d\n", appointments[i].start_time / 60, appointments[i].start_time % 60, appointments[i].end_time / 60, appointments[i].end_time % 60);
        printf("\n");
    }
}

// Function to get the current time
int get_current_time() {
    // Get the current time from the system
    time_t current_time = time(NULL);

    // Convert the current time to hours and minutes
    int hours = current_time / 3600;
    int minutes = (current_time % 3600) / 60;

    // Return the current time as a single integer
    return hours * 60 + minutes;
}

// Function to check if an appointment is overlapping with another appointment
int is_overlapping(int start_time, int end_time) {
    // Check if the start time of the new appointment is within the time range of any existing appointment
    for (int i = 0; i < num_appointments; i++) {
        if (start_time >= appointments[i].start_time && start_time < appointments[i].end_time) {
            return 1;
        }
    }

    // Check if the end time of the new appointment is within the time range of any existing appointment
    for (int i = 0; i < num_appointments; i++) {
        if (end_time > appointments[i].start_time && end_time <= appointments[i].end_time) {
            return 1;
        }
    }

    // Otherwise, the new appointment does not overlap with any existing appointment
    return 0;
}

// Main function
int main() {
    // Add some sample appointments to the schedule
    add_appointment("John Doe", "Meeting with client", 900, 1000);
    add_appointment("Jane Doe", "Doctor's appointment", 1100, 1200);
    add_appointment("Bill Smith", "Lunch with friend", 1230, 1330);

    // Print the schedule
    print_schedule();

    // Get the current time
    int current_time = get_current_time();

    // Check if there are any appointments scheduled for the current time
    for (int i = 0; i < num_appointments; i++) {
        if (current_time >= appointments[i].start_time && current_time < appointments[i].end_time) {
            // Print the current appointment
            printf("Current appointment:\n");
            printf("%s\n", appointments[i].name);
            printf("%s\n", appointments[i].description);
            printf("%d:%02d - %d:%02d\n", appointments[i].start_time / 60, appointments[i].start_time % 60, appointments[i].end_time / 60, appointments[i].end_time % 60);
            printf("\n");
        }
    }

    // Add a new appointment to the schedule
    char name[] = "New Appointment";
    char description[] = "This is a new appointment.";
    int start_time = 1400;
    int end_time = 1500;

    // Check if the new appointment overlaps with any existing appointment
    if (is_overlapping(start_time, end_time)) {
        printf("The new appointment overlaps with an existing appointment. It cannot be added to the schedule.\n");
    } else {
        // Add the new appointment to the schedule
        add_appointment(name, description, start_time, end_time);

        // Print the updated schedule
        print_schedule();
    }

    return 0;
}