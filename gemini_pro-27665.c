//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Appointment structure
typedef struct appointment {
    char name[50];
    char date[11];
    char time[6];
    char note[200];
} appointment_t;

// Appointment list size
#define LIST_SIZE 100

// Appointment list
appointment_t list[LIST_SIZE];

// Current appointment index
int current_index = 0;

// Function to add an appointment
void add_appointment(appointment_t appointment) {
    if (current_index < LIST_SIZE) {
        list[current_index++] = appointment;
    } else {
        printf("Appointment list is full!\n");
    }
}

// Function to print the appointment list
void print_list() {
    for (int i = 0; i < current_index; i++) {
        printf("%s %s %s %s\n", list[i].name, list[i].date, list[i].time, list[i].note);
    }
}

// Main function
int main() {
    // Sample appointments
    appointment_t appointment1 = {"John Doe", "2023-03-08", "10:00", "Meeting with client"};
    appointment_t appointment2 = {"Jane Smith", "2023-03-15", "14:00", "Doctor's appointment"};
    appointment_t appointment3 = {"Tom Jones", "2023-03-22", "16:00", "Dinner with friends"};

    // Add appointments to the list
    add_appointment(appointment1);
    add_appointment(appointment2);
    add_appointment(appointment3);

    // Print the appointment list
    print_list();

    return 0;
}