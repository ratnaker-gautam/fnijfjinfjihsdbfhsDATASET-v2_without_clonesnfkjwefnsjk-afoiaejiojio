//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Appointments 10

typedef struct Appointment {
    char name[50];
    char date[50];
    char time[50];
    struct Appointment* next;
} Appointment;

int main() {
    Appointment* head = NULL;
    int numAppointments = 0;

    // Menu options
    int menuChoice;

    // Loop until the user chooses to exit
    while (1) {
        // Display menu options
        printf("\nPlease select an option:");
        printf("\n1. Add Appointment");
        printf("\n2. List Appointments");
        printf("\n3. Exit");

        // Get the user's choice
        scanf("%d", &menuChoice);

        // Process the user's choice
        switch (menuChoice) {
            case 1:
                // Add an appointment
                addAppointment(&head, &numAppointments);
                break;
            case 2:
                // List appointments
                listAppointments(head);
                break;
            case 3:
                // Exit the program
                exit(0);
            default:
                // Invalid choice
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

void addAppointment(Appointment** head, int* numAppointments) {
    // Allocate memory for the new appointment
    Appointment* newAppointment = (Appointment*)malloc(sizeof(Appointment));

    // Get the user's name, date, and time
    printf("Enter your name:");
    scanf("%s", newAppointment->name);

    printf("Enter the date:");
    scanf("%s", newAppointment->date);

    printf("Enter the time:");
    scanf("%s", newAppointment->time);

    // Add the new appointment to the head of the list
    if (*head == NULL) {
        *head = newAppointment;
    } else {
        (*head)->next = newAppointment;
    }

    // Increment the number of appointments
    (*numAppointments)++;
}

void listAppointments(Appointment* head) {
    // Traverse the list of appointments
    while (head) {
        // Print the appointment information
        printf("Name: %s\n", head->name);
        printf("Date: %s\n", head->date);
        printf("Time: %s\n", head->time);
        printf("\n");
        head = head->next;
    }
}