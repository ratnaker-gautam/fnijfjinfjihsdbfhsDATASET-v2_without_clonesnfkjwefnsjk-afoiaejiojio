//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char date[11]; // Format: YYYY-MM-DD
    char time[6];  // Format: HH:MM
} Appointment;

void addAppointment(Appointment *appointments, int *count) {
    if (*count >= MAX_APPOINTMENTS) {
        printf("Appointment list is full!\n");
        return;
    }

    Appointment newAppointment;

    printf("Enter name of the appointment: ");
    scanf("%s", newAppointment.name);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", newAppointment.date);

    printf("Enter time (HH:MM): ");
    scanf("%s", newAppointment.time);

    appointments[*count] = newAppointment;
    (*count)++;
    printf("Appointment added successfully!\n");
}

void viewAppointments(Appointment *appointments, int count) {
    if (count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("Scheduled Appointments:\n");
    for (int i = 0; i < count; i++) {
        printf("Appointment %d:\n", i + 1);
        printf("  Name: %s\n", appointments[i].name);
        printf("  Date: %s\n", appointments[i].date);
        printf("  Time: %s\n", appointments[i].time);
    }
}

void deleteAppointment(Appointment *appointments, int *count) {
    if (*count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    int index;

    printf("Enter the appointment number to delete (1 - %d): ", *count);
    scanf("%d", &index);

    if (index < 1 || index > *count) {
        printf("Invalid appointment number.\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        appointments[i] = appointments[i + 1];
    }

    (*count)--;
    printf("Appointment deleted successfully!\n");
}

void saveAppointments(Appointment *appointments, int count) {
    FILE *file = fopen("appointments.txt", "w");
    if (!file) {
        printf("Error opening file to save appointments.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s\n", appointments[i].name, appointments[i].date, appointments[i].time);
    }

    fclose(file);
    printf("Appointments saved to appointments.txt.\n");
}

void loadAppointments(Appointment *appointments, int *count) {
    FILE *file = fopen("appointments.txt", "r");
    if (!file) {
        printf("No previous appointment data found.\n");
        return;
    }

    while (*count < MAX_APPOINTMENTS && fscanf(file, "%49[^,],%10[^,],%5s\n", 
        appointments[*count].name, appointments[*count].date, appointments[*count].time) == 3) {
        (*count)++;
    }

    fclose(file);
    printf("Appointments loaded: %d loaded.\n", *count);
}

void displayMenu() {
    printf("\nAppointment Scheduler\n");
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Delete Appointment\n");
    printf("4. Save Appointments\n");
    printf("5. Load Appointments\n");
    printf("6. Exit\n");
    printf("Select an option: ");
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    int option;

    loadAppointments(appointments, &count);

    while (1) {
        displayMenu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                addAppointment(appointments, &count);
                break;
            case 2:
                viewAppointments(appointments, count);
                break;
            case 3:
                deleteAppointment(appointments, &count);
                break;
            case 4:
                saveAppointments(appointments, count);
                break;
            case 5:
                loadAppointments(appointments, &count);
                break;
            case 6:
                printf("Exiting the program!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}