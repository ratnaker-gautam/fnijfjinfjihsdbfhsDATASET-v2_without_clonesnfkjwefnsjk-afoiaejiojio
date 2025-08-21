//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the appointment structure
struct Appointment {
    int id;
    char name[50];
    char date[10];
    char time[5];
    char duration[5];
};

// Define the appointment array
struct Appointment appointments[100];

// Function to add an appointment
void addAppointment(int id, char *name, char *date, char *time, char *duration) {
    // Create a new appointment
    struct Appointment appointment;
    appointment.id = id;
    strcpy(appointment.name, name);
    strcpy(appointment.date, date);
    strcpy(appointment.time, time);
    strcpy(appointment.duration, duration);

    // Add the appointment to the array
    appointments[id] = appointment;
}

// Function to display all appointments
void displayAppointments() {
    // Loop through the array and print each appointment
    for (int i = 0; i < 100; i++) {
        if (appointments[i].id != 0) {
            printf("Appointment %d: %s on %s at %s for %s minutes\n", appointments[i].id, appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].duration);
        }
    }
}

int main() {
    // Add some sample appointments
    addAppointment(1, "John", "12/12/2022", "10:00", "30");
    addAppointment(2, "Jane", "12/12/2022", "11:00", "60");
    addAppointment(3, "Bob", "12/12/2022", "12:00", "90");

    // Display all appointments
    displayAppointments();

    return 0;
}