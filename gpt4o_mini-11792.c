//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define NAME_LENGTH 50
#define DATE_LENGTH 11

typedef struct {
    char name[NAME_LENGTH];
    char date[DATE_LENGTH];
    char time[6];
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int appointment_count = 0;

void initialize_appointments() {
    for (int i = 0; i < MAX_APPOINTMENTS; i++) {
        appointments[i] = (Appointment){"", "", ""};
    }
}

void add_appointment() {
    if (appointment_count >= MAX_APPOINTMENTS) {
        printf("Appointment limit reached! Cannot add more appointments.\n");
        return;
    }

    Appointment new_appointment;
    printf("Enter appointment name: ");
    fgets(new_appointment.name, NAME_LENGTH, stdin);
    new_appointment.name[strcspn(new_appointment.name, "\n")] = '\0'; // Remove newline

    printf("Enter appointment date (YYYY-MM-DD): ");
    fgets(new_appointment.date, DATE_LENGTH, stdin);
    new_appointment.date[strcspn(new_appointment.date, "\n")] = '\0'; // Remove newline

    printf("Enter appointment time (HH:MM): ");
    fgets(new_appointment.time, 6, stdin);
    new_appointment.time[strcspn(new_appointment.time, "\n")] = '\0'; // Remove newline

    appointments[appointment_count] = new_appointment;
    appointment_count++;

    printf("Appointment added successfully!\n");
}

void display_appointments() {
    if (appointment_count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < appointment_count; i++) {
        printf("Appointment %d:\n", i + 1);
        printf("Name: %s\n", appointments[i].name);
        printf("Date: %s\n", appointments[i].date);
        printf("Time: %s\n", appointments[i].time);
        printf("---------------------\n");
    }
}

void delete_appointment() {
    if (appointment_count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    display_appointments();
    int index;
    printf("Enter appointment number to delete: ");
    scanf("%d", &index);
    getchar(); // Consume newline after number input

    if (index < 1 || index > appointment_count) {
        printf("Invalid appointment number.\n");
        return;
    }

    for (int i = index - 1; i < appointment_count - 1; i++) {
        appointments[i] = appointments[i + 1];
    }

    appointment_count--;
    printf("Appointment deleted successfully!\n");
}

void clear_console() {
    printf("\033[H\033[J");
}

void display_menu() {
    clear_console();
    printf("=== Appointment Scheduler ===\n");
    printf("1. Add Appointment\n");
    printf("2. Display Appointments\n");
    printf("3. Delete Appointment\n");
    printf("4. Exit\n");
    printf("=============================\n");
}

int main() {
    initialize_appointments();
    int choice;

    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline after number input

        switch (choice) {
            case 1:
                add_appointment();
                break;
            case 2:
                display_appointments();
                break;
            case 3:
                delete_appointment();
                break;
            case 4:
                printf("Exiting the appointment scheduler. Bye!\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
        }
        
        printf("Press Enter to continue...");
        getchar(); // Wait for user to acknowledge
    } while (choice != 4);

    return 0;
}