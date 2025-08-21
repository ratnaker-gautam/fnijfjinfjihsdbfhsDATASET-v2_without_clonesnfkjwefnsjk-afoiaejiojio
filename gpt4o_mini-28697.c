//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define APPOINTMENT_DESC_LENGTH 100

typedef struct Appointment {
    char description[APPOINTMENT_DESC_LENGTH];
    char date[11]; // Format: YYYY-MM-DD
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int appointment_count = 0;

void add_appointment() {
    if (appointment_count >= MAX_APPOINTMENTS) {
        printf("Appointment list is full!\n");
        return;
    }
    printf("Enter appointment description: ");
    scanf(" %[^\n]", appointments[appointment_count].description);
    printf("Enter appointment date (YYYY-MM-DD): ");
    scanf(" %[^\n]", appointments[appointment_count].date);
    appointment_count++;
    printf("Appointment added!\n");
    main_menu();
}

void view_appointments() {
    if (appointment_count == 0) {
        printf("No appointments available!\n");
    } else {
        printf("\nAppointments:\n");
        for (int i = 0; i < appointment_count; i++) {
            printf("%d: %s on %s\n", i + 1, appointments[i].description, appointments[i].date);
        }
    }
    main_menu();
}

void delete_appointment() {
    if (appointment_count == 0) {
        printf("No appointments to delete!\n");
        main_menu();
        return;
    }

    view_appointments();
    int index;
    printf("Enter the appointment number to delete: ");
    scanf("%d", &index);
    if (index < 1 || index > appointment_count) {
        printf("Invalid appointment number!\n");
    } else {
        for (int i = index - 1; i < appointment_count - 1; i++) {
            appointments[i] = appointments[i + 1]; // Shift appointments left
        }
        appointment_count--;
        printf("Appointment deleted!\n");
    }
    main_menu();
}

void main_menu() {
    int choice;
    printf("\nAppointment Scheduler Menu:\n");
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Delete Appointment\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            add_appointment();
            break;
        case 2:
            view_appointments();
            break;
        case 3:
            delete_appointment();
            break;
        case 4:
            printf("Exiting the program.\n");
            exit(0);
        default:
            printf("Invalid choice, please try again.\n");
            main_menu();
    }
}

int main() {
    printf("Welcome to the Appointment Scheduler!\n");
    main_menu();
    return 0;
}