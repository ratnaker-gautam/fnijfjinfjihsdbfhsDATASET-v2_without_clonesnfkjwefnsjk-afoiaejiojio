//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: Romeo and Juliet
// Romeo and Juliet-style appointment scheduler

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent an appointment
struct Appointment {
    char name[50];
    char date[10];
    char time[5];
};

// Function to print an appointment
void printAppointment(struct Appointment appointment) {
    printf("%s, %s, %s\n", appointment.name, appointment.date, appointment.time);
}

// Function to add an appointment to a list
void addAppointment(struct Appointment appointment, struct Appointment* appointments, int* size) {
    appointments[*size] = appointment;
    *size += 1;
}

// Function to search for an appointment by name
struct Appointment* searchAppointment(struct Appointment* appointments, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            return &appointments[i];
        }
    }
    return NULL;
}

// Function to delete an appointment
void deleteAppointment(struct Appointment* appointments, int* size, char* name) {
    struct Appointment* appointment = searchAppointment(appointments, *size, name);
    if (appointment != NULL) {
        for (int i = 0; i < *size; i++) {
            if (appointments[i].name == appointment->name) {
                for (int j = i; j < *size; j++) {
                    appointments[j] = appointments[j + 1];
                }
                *size -= 1;
                break;
            }
        }
    }
}

// Function to update an appointment
void updateAppointment(struct Appointment* appointments, int* size, char* name, char* date, char* time) {
    struct Appointment* appointment = searchAppointment(appointments, *size, name);
    if (appointment != NULL) {
        strcpy(appointment->date, date);
        strcpy(appointment->time, time);
    }
}

int main() {
    struct Appointment appointments[100];
    int size = 0;

    // Add appointments
    addAppointment((struct Appointment){"Romeo", "Tomorrow", "10:00"}, appointments, &size);
    addAppointment((struct Appointment){"Juliet", "Tomorrow", "12:00"}, appointments, &size);
    addAppointment((struct Appointment){"Romeo", "Next Week", "15:00"}, appointments, &size);
    addAppointment((struct Appointment){"Juliet", "Next Week", "17:00"}, appointments, &size);

    // Print appointments
    for (int i = 0; i < size; i++) {
        printAppointment(appointments[i]);
    }

    // Search for an appointment
    struct Appointment* appointment = searchAppointment(appointments, size, "Romeo");
    if (appointment != NULL) {
        printf("Found Romeo's appointment: %s, %s, %s\n", appointment->name, appointment->date, appointment->time);
    } else {
        printf("Romeo has no appointment.\n");
    }

    // Delete an appointment
    deleteAppointment(appointments, &size, "Romeo");
    printf("Romeo's appointment deleted.\n");

    // Update an appointment
    updateAppointment(appointments, &size, "Juliet", "Yesterday", "11:00");
    printf("Juliet's appointment updated.\n");

    // Print appointments
    for (int i = 0; i < size; i++) {
        printAppointment(appointments[i]);
    }

    return 0;
}