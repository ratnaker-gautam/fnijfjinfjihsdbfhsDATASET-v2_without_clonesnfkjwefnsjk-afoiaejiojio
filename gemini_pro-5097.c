//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    char date[11];
    char time[6];
    int duration;
} Appointment;

int main() {
    // Initialize the array of appointments
    Appointment appointments[MAX_APPOINTMENTS];

    // Initialize the number of appointments to 0
    int num_appointments = 0;

    // Get the current date and time
    time_t current_time = time(NULL);
    struct tm *current_tm = localtime(&current_time);

    // Main loop
    while (1) {
        // Display the main menu
        printf("\nAppointment Scheduler\n");
        printf("1. Add an appointment\n");
        printf("2. View appointments\n");
        printf("3. Delete an appointment\n");
        printf("4. Quit\n");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Process the user's choice
        switch (choice) {
            case 1:
                // Get the appointment details
                printf("Enter your name: ");
                scanf("%s", appointments[num_appointments].name);
                printf("Enter the date (YYYY-MM-DD): ");
                scanf("%s", appointments[num_appointments].date);
                printf("Enter the time (HH:MM): ");
                scanf("%s", appointments[num_appointments].time);
                printf("Enter the duration (in minutes): ");
                scanf("%d", &appointments[num_appointments].duration);

                // Increment the number of appointments
                num_appointments++;

                break;
            case 2:
                // Display the appointments
                printf("\nAppointments:\n");
                for (int i = 0; i < num_appointments; i++) {
                    printf("%s %s %s %d\n", appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].duration);
                }

                break;
            case 3:
                // Get the index of the appointment to delete
                int index;
                printf("Enter the index of the appointment to delete: ");
                scanf("%d", &index);

                // Delete the appointment
                for (int i = index; i < num_appointments - 1; i++) {
                    appointments[i] = appointments[i + 1];
                }

                // Decrement the number of appointments
                num_appointments--;

                break;
            case 4:
                // Quit the program
                exit(0);
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }

    return 0;
}