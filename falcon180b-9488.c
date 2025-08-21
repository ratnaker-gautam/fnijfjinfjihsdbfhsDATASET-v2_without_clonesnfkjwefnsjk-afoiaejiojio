//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of appointments that can be scheduled
#define MAX_APPOINTMENTS 100

// Define the structure for an appointment
typedef struct {
    char name[50]; // Name of the person who made the appointment
    time_t appointment_time; // Time of the appointment in seconds since epoch
    char description[100]; // Description of the appointment
} Appointment;

// Function to print the appointments in a readable format
void print_appointments(Appointment appointments[], int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s at %s\n", appointments[i].name, appointments[i].description, ctime(&appointments[i].appointment_time));
    }
}

// Function to schedule an appointment
int schedule_appointment(Appointment appointments[], int num_appointments, char name[], time_t appointment_time, char description[]) {
    // Check if there is space to schedule a new appointment
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Sorry, I cannot schedule any more appointments.\n");
        return 0;
    }

    // Add the new appointment to the end of the list
    strcpy(appointments[num_appointments].name, name);
    appointments[num_appointments].appointment_time = appointment_time;
    strcpy(appointments[num_appointments].description, description);
    num_appointments++;

    return 1;
}

// Function to cancel an appointment
int cancel_appointment(Appointment appointments[], int num_appointments, char name[]) {
    // Search for the appointment with the given name
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            // Remove the appointment from the list
            for (int j = i; j < num_appointments - 1; j++) {
                strcpy(appointments[j].name, appointments[j+1].name);
                appointments[j].appointment_time = appointments[j+1].appointment_time;
                strcpy(appointments[j].description, appointments[j+1].description);
            }
            num_appointments--;
            return 1;
        }
    }

    // Appointment not found
    printf("Sorry, I could not find an appointment with that name.\n");
    return 0;
}

// Function to print the current time
void print_current_time() {
    time_t now = time(NULL);
    printf("Current time: %s\n", ctime(&now));
}

// Main function
int main() {
    // Initialize the appointment list
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    // Print the initial appointment list
    print_appointments(appointments, num_appointments);

    // Schedule some appointments
    schedule_appointment(appointments, num_appointments, "John", 1634567200, "Meeting with boss");
    schedule_appointment(appointments, num_appointments, "Jane", 1634653600, "Doctor appointment");
    schedule_appointment(appointments, num_appointments, "Bob", 1634740000, "Lunch with friend");

    // Print the updated appointment list
    print_appointments(appointments, num_appointments);

    // Cancel an appointment
    cancel_appointment(appointments, num_appointments, "Jane");

    // Print the updated appointment list
    print_appointments(appointments, num_appointments);

    // Print the current time
    print_current_time();

    return 0;
}