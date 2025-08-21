//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: paranoid
/*
 * A paranoid appointment scheduler program
 *
 * Uses a doubly-linked list to store appointments
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for an appointment
struct appointment {
    char* name;
    char* date;
    char* time;
    struct appointment* next;
    struct appointment* prev;
};

// Doubly-linked list of appointments
struct appointment* appointments = NULL;

// Adds an appointment to the list
void add_appointment(char* name, char* date, char* time) {
    struct appointment* new_appointment = (struct appointment*)malloc(sizeof(struct appointment));
    new_appointment->name = name;
    new_appointment->date = date;
    new_appointment->time = time;
    new_appointment->next = NULL;
    new_appointment->prev = NULL;

    if (appointments == NULL) {
        appointments = new_appointment;
    } else {
        struct appointment* current = appointments;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_appointment;
        new_appointment->prev = current;
    }
}

// Removes an appointment from the list
void remove_appointment(char* name, char* date, char* time) {
    struct appointment* current = appointments;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0 && strcmp(current->date, date) == 0 && strcmp(current->time, time) == 0) {
            if (current->prev != NULL) {
                current->prev->next = current->next;
            } else {
                appointments = current->next;
            }
            if (current->next != NULL) {
                current->next->prev = current->prev;
            }
            free(current);
            break;
        }
        current = current->next;
    }
}

// Prints the list of appointments
void print_appointments() {
    struct appointment* current = appointments;
    while (current != NULL) {
        printf("Appointment: %s, %s, %s\n", current->name, current->date, current->time);
        current = current->next;
    }
}

int main() {
    // Add some appointments
    add_appointment("John Doe", "01/01/2023", "10:00 AM");
    add_appointment("Jane Doe", "01/01/2023", "11:00 AM");
    add_appointment("Bob Smith", "01/01/2023", "12:00 PM");

    // Remove an appointment
    remove_appointment("Bob Smith", "01/01/2023", "12:00 PM");

    // Print the list of appointments
    print_appointments();

    return 0;
}