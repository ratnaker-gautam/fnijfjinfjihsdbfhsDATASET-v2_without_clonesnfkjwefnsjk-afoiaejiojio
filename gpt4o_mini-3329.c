//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define DATE_SIZE 11
#define TIME_SIZE 6
#define NAME_SIZE 50

typedef struct {
    char date[DATE_SIZE];
    char time[TIME_SIZE];
    char name[NAME_SIZE];
} Appointment;

// Function prototypes
void addAppointment(Appointment *appointments, int *count);
void viewAppointments(Appointment *appointments, int count);
void deleteAppointment(Appointment *appointments, int *count);
void saveAppointments(Appointment *appointments, int count);
void loadAppointments(Appointment *appointments, int *count);
void printMenu();

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int appointmentCount = 0;

    loadAppointments(appointments, &appointmentCount);
    
    int choice;
    do {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                addAppointment(appointments, &appointmentCount);
                break;
            case 2:
                viewAppointments(appointments, appointmentCount);
                break;
            case 3:
                deleteAppointment(appointments, &appointmentCount);
                break;
            case 4:
                saveAppointments(appointments, appointmentCount);
                printf("Appointments saved!\n");
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void printMenu() {
    printf("\n--- Appointment Scheduler ---\n");
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Delete Appointment\n");
    printf("4. Save Appointments\n");
    printf("5. Exit\n");
}

void addAppointment(Appointment *appointments, int *count) {
    if (*count >= MAX_APPOINTMENTS) {
        printf("Appointment list is full!\n");
        return;
    }

    Appointment newAppointment;
    printf("Enter appointment date (YYYY-MM-DD): ");
    fgets(newAppointment.date, DATE_SIZE, stdin);
    newAppointment.date[strcspn(newAppointment.date, "\n")] = 0; // Remove newline

    printf("Enter appointment time (HH:MM): ");
    fgets(newAppointment.time, TIME_SIZE, stdin);
    newAppointment.time[strcspn(newAppointment.time, "\n")] = 0; // Remove newline

    printf("Enter client's name: ");
    fgets(newAppointment.name, NAME_SIZE, stdin);
    newAppointment.name[strcspn(newAppointment.name, "\n")] = 0; // Remove newline

    appointments[*count] = newAppointment;
    (*count)++;
    printf("Appointment added!\n");
}

void viewAppointments(Appointment *appointments, int count) {
    if (count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Date: %s, Time: %s, Name: %s\n", i + 1, appointments[i].date, appointments[i].time, appointments[i].name);
    }
}

void deleteAppointment(Appointment *appointments, int *count) {
    if (*count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    int index;
    printf("Enter the appointment number to delete (1-%d): ", *count);
    scanf("%d", &index);
    getchar(); // Consume newline

    if (index < 1 || index > *count) {
        printf("Invalid appointment number.\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    (*count)--;
    printf("Appointment deleted!\n");
}

void saveAppointments(Appointment *appointments, int count) {
    FILE *file = fopen("appointments.txt", "w");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s\n", appointments[i].date, appointments[i].time, appointments[i].name);
    }

    fclose(file);
}

void loadAppointments(Appointment *appointments, int *count) {
    FILE *file = fopen("appointments.txt", "r");
    if (!file) {
        return; // No file means no prior appointments
    }

    while (fscanf(file, "%10[^,],%5[^,],%49[^\n]\n", appointments[*count].date, appointments[*count].time, appointments[*count].name) == 3) {
        (*count)++;
    }

    fclose(file);
}