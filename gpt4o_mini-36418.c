//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_DESC_LENGTH 256

typedef struct {
    char description[MAX_DESC_LENGTH];
    char date[11]; // Format: YYYY-MM-DD
    char time[6];  // Format: HH:MM
} Appointment;

void displayMenu();
void addAppointment();
void viewAppointments();
void deleteAppointment();
void saveAppointments(Appointment* appointments, int count);
int loadAppointments(Appointment* appointments);

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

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
                printf("Exiting the Appointment Scheduler.\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Appointment Scheduler ---\n");
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Delete Appointment\n");
    printf("4. Exit\n");
}

void addAppointment() {
    Appointment appointment;
    FILE *file = fopen("appointments.txt", "a");
    
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter appointment description: ");
    fgets(appointment.description, MAX_DESC_LENGTH, stdin);
    appointment.description[strcspn(appointment.description, "\n")] = '\0'; // Remove newline

    printf("Enter date (YYYY-MM-DD): ");
    fgets(appointment.date, 11, stdin);
    appointment.date[strcspn(appointment.date, "\n")] = '\0'; // Remove newline

    printf("Enter time (HH:MM): ");
    fgets(appointment.time, 6, stdin);
    appointment.time[strcspn(appointment.time, "\n")] = '\0'; // Remove newline

    fprintf(file, "%s,%s,%s\n", appointment.description, appointment.date, appointment.time);
    fclose(file);
    printf("Appointment added successfully!\n");
}

void viewAppointments() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = loadAppointments(appointments);

    if (count == 0) {
        printf("No appointments found.\n");
        return;
    }

    printf("\n--- Current Appointments ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s on %s at %s\n", i + 1, appointments[i].description, appointments[i].date, appointments[i].time);
    }
}

void deleteAppointment() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = loadAppointments(appointments);

    if (count == 0) {
        printf("No appointments found to delete.\n");
        return;
    }

    int choice;
    printf("\nChoose an appointment to delete (1-%d): ", count);
    scanf("%d", &choice);
    getchar(); // Consume newline

    if (choice < 1 || choice > count) {
        printf("Invalid choice!\n");
        return;
    }

    FILE *file = fopen("appointments.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (i + 1 != choice) {
            fprintf(file, "%s,%s,%s\n", appointments[i].description, appointments[i].date, appointments[i].time);
        }
    }
    fclose(file);
    printf("Appointment deleted successfully!\n");
}

int loadAppointments(Appointment* appointments) {
    FILE *file = fopen("appointments.txt", "r");
    
    if (file == NULL) {
        return 0; // No appointments found
    }

    int count = 0;
    while (fscanf(file, "%255[^,],%10[^,],%5[^\n]\n", appointments[count].description, appointments[count].date, appointments[count].time) != EOF) {
        count++;
        if (count >= MAX_APPOINTMENTS) break; // Avoid buffer overflow
    }
    fclose(file);
    return count;
}