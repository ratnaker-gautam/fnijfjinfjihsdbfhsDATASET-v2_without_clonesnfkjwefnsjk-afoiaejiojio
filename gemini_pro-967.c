//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 10

// Define the structure of an appointment
typedef struct appointment {
    char name[50];
    char date[20];
    char time[20];
    char location[50];
    char description[200];
} appointment;

// Function to create a new appointment
appointment* create_appointment(char* name, char* date, char* time, char* location, char* description) {
    // Allocate memory for the new appointment
    appointment* new_appointment = (appointment*)malloc(sizeof(appointment));

    // Copy the data into the new appointment
    strcpy(new_appointment->name, name);
    strcpy(new_appointment->date, date);
    strcpy(new_appointment->time, time);
    strcpy(new_appointment->location, location);
    strcpy(new_appointment->description, description);

    // Return the new appointment
    return new_appointment;
}

// Function to print an appointment
void print_appointment(appointment* appointment) {
    // Print the appointment details
    printf("Name: %s\n", appointment->name);
    printf("Date: %s\n", appointment->date);
    printf("Time: %s\n", appointment->time);
    printf("Location: %s\n", appointment->location);
    printf("Description: %s\n\n", appointment->description);
}

// Function to add an appointment to the schedule
void add_appointment(appointment** schedule, int* num_appointments, appointment* new_appointment) {
    // Check if the schedule is full
    if (*num_appointments == MAX_APPOINTMENTS) {
        printf("The schedule is full. Please try again later.\n");
        return;
    }

    // Add the new appointment to the schedule
    schedule[*num_appointments] = new_appointment;
    *num_appointments += 1;
}

// Function to remove an appointment from the schedule
void remove_appointment(appointment** schedule, int* num_appointments, int index) {
    // Check if the index is valid
    if (index < 0 || index >= *num_appointments) {
        printf("Invalid index. Please try again.\n");
        return;
    }

    // Remove the appointment from the schedule
    for (int i = index; i < *num_appointments - 1; i++) {
        schedule[i] = schedule[i + 1];
    }
    *num_appointments -= 1;
}

// Function to print the schedule
void print_schedule(appointment** schedule, int num_appointments) {
    // Print the schedule header
    printf("Your appointments:\n");

    // Print each appointment in the schedule
    for (int i = 0; i < num_appointments; i++) {
        print_appointment(schedule[i]);
    }
}

// Function to get the user's input
char* get_input(char* prompt) {
    // Allocate memory for the input
    char* input = (char*)malloc(256);

    // Get the user's input
    printf("%s", prompt);
    fgets(input, 256, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Return the input
    return input;
}

// Function to main
int main() {
    // Create an array of appointments
    appointment* schedule[MAX_APPOINTMENTS];

    // Initialize the number of appointments to 0
    int num_appointments = 0;

    // Main loop
    while (1) {
        // Print the menu
        printf("-----------------------------------------------------\n");
        printf("1. Add an appointment\n");
        printf("2. Remove an appointment\n");
        printf("3. Print the schedule\n");
        printf("4. Quit\n");
        printf("-----------------------------------------------------\n");

        // Get the user's choice
        char* choice = get_input("Enter your choice: ");

        // Handle the user's choice
        switch (*choice) {
            case '1': // Add an appointment
                // Get the appointment details
                char* name = get_input("Name: ");
                char* date = get_input("Date: ");
                char* time = get_input("Time: ");
                char* location = get_input("Location: ");
                char* description = get_input("Description: ");

                // Create a new appointment
                appointment* new_appointment = create_appointment(name, date, time, location, description);

                // Add the new appointment to the schedule
                add_appointment(schedule, &num_appointments, new_appointment);

                // Print a success message
                printf("Appointment added successfully.\n");
                break;
            case '2': // Remove an appointment
                // Get the index of the appointment to remove
                int index = atoi(get_input("Index: "));

                // Remove the appointment from the schedule
                remove_appointment(schedule, &num_appointments, index);

                // Print a success message
                printf("Appointment removed successfully.\n");
                break;
            case '3': // Print the schedule
                // Print the schedule
                print_schedule(schedule, num_appointments);
                break;
            case '4': // Quit
                // Quit the program
                return 0;
            default:
                // Invalid choice
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}