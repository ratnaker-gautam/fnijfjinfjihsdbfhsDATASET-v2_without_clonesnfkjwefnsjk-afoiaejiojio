//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define STRING_LENGTH 50
#define FILE_NAME "appointments.txt"

typedef struct {
    char title[STRING_LENGTH];
    char date[STRING_LENGTH];
    char time[STRING_LENGTH];
} Appointment;

void loadAppointments(Appointment appointments[], int *count);
void saveAppointment(Appointment appointment);
void addAppointment(Appointment appointments[], int *count);
void viewAppointments(Appointment appointments[], int count);
void deleteAppointment(Appointment appointments[], int *count);

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    loadAppointments(appointments, &count);
    
    int choice;
    do {
        printf("\nAppointment Scheduler Menu:\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Delete Appointment\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume the newline character

        switch(choice) {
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
                printf("Exiting the scheduler. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}

void loadAppointments(Appointment appointments[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("No previous appointments found. Starting fresh.\n");
        return;
    }
    
    while (fscanf(file, "%49s %49s %49s", 
                  appointments[*count].title, 
                  appointments[*count].date, 
                  appointments[*count].time) == 3) {
        (*count)++;
    }
    
    fclose(file);
}

void saveAppointment(Appointment appointment) {
    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        printf("Error saving the appointment.\n");
        return;
    }
    
    fprintf(file, "%s %s %s\n", appointment.title, appointment.date, appointment.time);
    fclose(file);
}

void addAppointment(Appointment appointments[], int *count) {
    Appointment appointment;

    printf("Enter appointment title: ");
    fgets(appointment.title, STRING_LENGTH, stdin);
    appointment.title[strcspn(appointment.title, "\n")] = '\0'; // Remove newline character

    printf("Enter appointment date (YYYY-MM-DD): ");
    fgets(appointment.date, STRING_LENGTH, stdin);
    appointment.date[strcspn(appointment.date, "\n")] = '\0'; // Remove newline character

    printf("Enter appointment time (HH:MM): ");
    fgets(appointment.time, STRING_LENGTH, stdin);
    appointment.time[strcspn(appointment.time, "\n")] = '\0'; // Remove newline character

    appointments[*count] = appointment;
    (*count)++;
    saveAppointment(appointment);
    printf("Appointment added successfully!\n");
}

void viewAppointments(Appointment appointments[], int count) {
    if (count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s on %s at %s\n", i + 1, appointments[i].title, appointments[i].date, appointments[i].time);
    }
}

void deleteAppointment(Appointment appointments[], int *count) {
    if (*count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    viewAppointments(appointments, *count);
    int index;
    printf("Enter the number of the appointment to delete: ");
    scanf("%d", &index);
    getchar(); // consume the newline character

    if (index < 1 || index > *count) {
        printf("Invalid appointment number.\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    (*count)--;

    // Rewrite the appointments to the file
    FILE *file = fopen(FILE_NAME, "w");
    for (int i = 0; i < *count; i++) {
        fprintf(file, "%s %s %s\n", appointments[i].title, appointments[i].date, appointments[i].time);
    }
    fclose(file);
    printf("Appointment deleted successfully!\n");
}