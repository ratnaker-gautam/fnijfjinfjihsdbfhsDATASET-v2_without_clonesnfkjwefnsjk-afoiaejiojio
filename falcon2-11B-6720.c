//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to find the index of the appointment that should be rescheduled
int appointment_scheduler(char **appointments, int num_appointments) {
    int i, rescheduled_index = -1;

    // Loop through each appointment
    for (i = 0; i < num_appointments; i++) {
        char appointment_name[50];
        char appointment_time[10];

        // Get the appointment name and time
        strcpy(appointment_name, appointments[i]);
        strcpy(appointment_time, appointments[i + 1]);

        // Check if the appointment is a medical appointment
        if (strcmp(appointment_name, "doctor") == 0 || strcmp(appointment_name, "dentist") == 0) {
            int appointment_time_int = atoi(appointment_time);

            // Check the time of the appointment and reschedule it if necessary
            switch (appointment_time_int) {
                case 7:
                    rescheduled_index = i;
                    break;
                case 8:
                    rescheduled_index = i + 1;
                    break;
                case 9:
                    rescheduled_index = i + 2;
                    break;
                default:
                    break;
            }
        }
    }

    return rescheduled_index;
}

int main() {
    int num_appointments = 3;
    char *appointments[] = {"doctor", "7:00 AM", "dentist", "8:00 AM", "9:00 AM"};

    // Call the appointment scheduler function
    int rescheduled_index = appointment_scheduler(appointments, num_appointments);

    // Print the result
    if (rescheduled_index == -1) {
        printf("No appointments found\n");
    } else {
        printf("Rescheduled appointment: %d\n", rescheduled_index);
    }

    return 0;
}