//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define FILENAME "appointments.txt"

typedef struct {
    char title[50];
    char date[11]; // Format: YYYY-MM-DD
    char time[6];  // Format: HH:MM
} Appointment;

void addAppointment();
void viewAppointments();
void deleteAppointment();
void loadAppointments(Appointment appointments[], int *count);
void saveAppointments(Appointment appointments[], int count);

int main() {
    int choice;

    do {
        printf("****************************************\n");
        printf("         Appointment Scheduler          \n");
        printf("****************************************\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Delete Appointment\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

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
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addAppointment() {
    Appointment appointment;
    FILE *file = fopen(FILENAME, "a");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter appointment title: ");
    scanf(" %[^\n]", appointment.title);
    printf("Enter appointment date (YYYY-MM-DD): ");
    scanf("%s", appointment.date);
    printf("Enter appointment time (HH:MM): ");
    scanf("%s", appointment.time);

    fprintf(file, "%s,%s,%s\n", appointment.title, appointment.date, appointment.time);
    fclose(file);
    printf("Appointment added successfully!\n");
}

void viewAppointments() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    loadAppointments(appointments, &count);

    if (count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s on %s at %s\n", i + 1, appointments[i].title, appointments[i].date, appointments[i].time);
    }
}

void deleteAppointment() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    loadAppointments(appointments, &count);

    if (count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    viewAppointments();
    int index;
    printf("Enter the number of the appointment to delete: ");
    scanf("%d", &index);

    if (index < 1 || index > count) {
        printf("Invalid selection.\n");
        return;
    }

    for (int i = index - 1; i < count - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    count--;

    saveAppointments(appointments, count);
    printf("Appointment deleted successfully!\n");
}

void loadAppointments(Appointment appointments[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        *count = 0;
        return;
    }

    while (fscanf(file, "%49[^,],%10[^,],%5[^\n]\n", appointments[*count].title, appointments[*count].date, appointments[*count].time) != EOF) {
        (*count)++;
    }
    fclose(file);
}

void saveAppointments(Appointment appointments[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error opening file for saving appointments.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s\n", appointments[i].title, appointments[i].date, appointments[i].time);
    }
    fclose(file);
}