//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Define a structure to store appointment details
typedef struct {
    char name[50];
    char date[10];
    char start_time[10];
    char end_time[10];
    int duration;
} Appointment;

int main() {
    // Create an array to store appointments
    Appointment appointments[100];

    // Initialize the appointment array with some default values
    for (int i = 0; i < 100; i++) {
        strcpy(appointments[i].name, "John Doe");
        strcpy(appointments[i].date, "2022-01-01");
        strcpy(appointments[i].start_time, "09:00:00");
        strcpy(appointments[i].end_time, "10:00:00");
        appointments[i].duration = 60;
    }

    // Print the appointment array
    printf("Appointments:\n");
    for (int i = 0; i < 100; i++) {
        printf("Name: %s\n", appointments[i].name);
        printf("Date: %s\n", appointments[i].date);
        printf("Start Time: %s\n", appointments[i].start_time);
        printf("End Time: %s\n", appointments[i].end_time);
        printf("Duration: %d minutes\n", appointments[i].duration);
        printf("\n");
    }

    // Add a new appointment to the array
    Appointment new_appointment;
    strcpy(new_appointment.name, "Jane Smith");
    strcpy(new_appointment.date, "2022-01-02");
    strcpy(new_appointment.start_time, "10:00:00");
    strcpy(new_appointment.end_time, "11:00:00");
    new_appointment.duration = 60;
    appointments[99] = new_appointment;

    // Print the updated appointment array
    printf("Updated Appointments:\n");
    for (int i = 0; i < 100; i++) {
        printf("Name: %s\n", appointments[i].name);
        printf("Date: %s\n", appointments[i].date);
        printf("Start Time: %s\n", appointments[i].start_time);
        printf("End Time: %s\n", appointments[i].end_time);
        printf("Duration: %d minutes\n", appointments[i].duration);
        printf("\n");
    }

    // Free the memory allocated for the appointment array
    for (int i = 0; i < 100; i++) {
        free(appointments[i].name);
        free(appointments[i].date);
        free(appointments[i].start_time);
        free(appointments[i].end_time);
    }

    return 0;
}