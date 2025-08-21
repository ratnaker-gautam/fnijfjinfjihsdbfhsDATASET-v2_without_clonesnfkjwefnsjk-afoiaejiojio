//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: ultraprecise
// Appointment Scheduler
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Appointment structure
typedef struct {
    char* name;
    char* date;
    char* time;
    char* duration;
} Appointment;

// Appointment array
Appointment appointments[10];

// Function to add an appointment
void addAppointment(char* name, char* date, char* time, char* duration) {
    int i;
    for (i = 0; i < 10; i++) {
        if (appointments[i].name == NULL) {
            appointments[i].name = name;
            appointments[i].date = date;
            appointments[i].time = time;
            appointments[i].duration = duration;
            break;
        }
    }
}

// Function to delete an appointment
void deleteAppointment(char* name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (appointments[i].name == name) {
            appointments[i].name = NULL;
            appointments[i].date = NULL;
            appointments[i].time = NULL;
            appointments[i].duration = NULL;
            break;
        }
    }
}

// Function to search for an appointment
void searchAppointment(char* name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (appointments[i].name == name) {
            printf("Appointment found: %s %s %s %s\n", appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].duration);
            break;
        }
    }
}

int main() {
    // Add appointments
    addAppointment("John", "10/12/2022", "10:00 AM", "30 minutes");
    addAppointment("Jane", "10/12/2022", "11:00 AM", "1 hour");
    addAppointment("Bob", "10/12/2022", "12:00 PM", "2 hours");
    addAppointment("Alice", "10/12/2022", "02:00 PM", "3 hours");

    // Delete an appointment
    deleteAppointment("Bob");

    // Search for an appointment
    searchAppointment("Jane");

    return 0;
}