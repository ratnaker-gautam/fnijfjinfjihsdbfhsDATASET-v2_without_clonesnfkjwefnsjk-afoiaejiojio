//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define FILENAME "appointments.txt"

struct Appointment {
    char title[50];
    char date[11]; // Format: YYYY-MM-DD
    char time[6];  // Format: HH:MM
};

void addAppointment();
void viewAppointments();
void deleteAppointment();
void loadAppointments(struct Appointment *appointments, int *count);
void saveAppointments(struct Appointment *appointments, int count);

int main() {
    int choice;

    while (1) {
        printf("\n--- Appointment Scheduler ---\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Delete Appointment\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // to consume newline character after choice input

        switch (choice) {
            case 1:
                addAppointment();
                break;
            case 2:
                viewAppointments();
                break;
            case 3:
                deleteAppointment();
                break;
            case 4:
                printf("Exiting the scheduler. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void addAppointment() {
    struct Appointment appointment;
    FILE *file = fopen(FILENAME, "a");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    printf("Enter appointment title: ");
    fgets(appointment.title, sizeof(appointment.title), stdin);
    appointment.title[strcspn(appointment.title, "\n")] = '\0'; // Remove trailing newline

    printf("Enter appointment date (YYYY-MM-DD): ");
    fgets(appointment.date, sizeof(appointment.date), stdin);
    appointment.date[strcspn(appointment.date, "\n")] = '\0';

    printf("Enter appointment time (HH:MM): ");
    fgets(appointment.time, sizeof(appointment.time), stdin);
    appointment.time[strcspn(appointment.time, "\n")] = '\0';

    fprintf(file, "%s|%s|%s\n", appointment.title, appointment.date, appointment.time);
    fclose(file);
    printf("Appointment added successfully!\n");
}

void viewAppointments() {
    struct Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    
    loadAppointments(appointments, &count);

    if (count == 0) {
        printf("No appointments found.\n");
        return;
    }

    printf("\n--- Appointments ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s on %s at %s\n", i + 1, appointments[i].title, appointments[i].date, appointments[i].time);
    }
}

void deleteAppointment() {
    struct Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    
    loadAppointments(appointments, &count);
    
    if (count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    viewAppointments();
    int id;
    printf("Enter appointment number to delete: ");
    scanf("%d", &id);
    getchar(); // to consume newline

    if (id < 1 || id > count) {
        printf("Invalid appointment number.\n");
        return;
    }

    FILE *file = fopen(FILENAME, "w");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (i != id - 1) { // Skip the appointment to delete
            fprintf(file, "%s|%s|%s\n", appointments[i].title, appointments[i].date, appointments[i].time);
        }
    }

    fclose(file);
    printf("Appointment deleted successfully!\n");
}

void loadAppointments(struct Appointment *appointments, int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        return; // If the file doesn't exist, just return
    }

    while (fscanf(file, "%49[^|]|%10[^|]|%5[^\n]\n", appointments[*count].title, appointments[*count].date, appointments[*count].time) != EOF) {
        (*count)++;
    }
    fclose(file);
}