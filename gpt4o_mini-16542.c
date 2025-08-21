//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define NAME_LENGTH 50
#define DATE_LENGTH 20
#define TIME_LENGTH 10

typedef struct {
    char name[NAME_LENGTH];
    char date[DATE_LENGTH];
    char time[TIME_LENGTH];
} Appointment;

Appointment* appointments;
int appointmentCount = 0;

void addAppointment() {
    if (appointmentCount >= MAX_APPOINTMENTS) {
        printf("Maximum appointments reached. Cannot add more.\n");
        return;
    }
    
    Appointment newAppointment;
    printf("Enter your name: ");
    scanf(" %[^\n]", newAppointment.name);  // Reads string with spaces
    printf("Enter appointment date (YYYY-MM-DD): ");
    scanf(" %[^\n]", newAppointment.date);
    printf("Enter appointment time (HH:MM): ");
    scanf(" %[^\n]", newAppointment.time);
    
    appointments[appointmentCount++] = newAppointment;
    printf("Appointment added successfully!\n");
}

void viewAppointments() {
    if (appointmentCount == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < appointmentCount; i++) {
        printf("%d: %s on %s at %s\n", i + 1, appointments[i].name, appointments[i].date, appointments[i].time);
    }
}

void deleteAppointment() {
    if (appointmentCount == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    int appointmentIndex;
    viewAppointments();
    printf("Enter the appointment number to delete: ");
    scanf("%d", &appointmentIndex);

    if (appointmentIndex < 1 || appointmentIndex > appointmentCount) {
        printf("Invalid appointment number.\n");
        return;
    }

    for (int i = appointmentIndex - 1; i < appointmentCount - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    
    appointmentCount--;
    printf("Appointment deleted successfully!\n");
}

void saveAppointments() {
    FILE *file = fopen("appointments.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < appointmentCount; i++) {
        fprintf(file, "%s,%s,%s\n", appointments[i].name, appointments[i].date, appointments[i].time);
    }
    
    fclose(file);
    printf("Appointments saved to appointments.txt.\n");
}

void loadAppointments() {
    FILE *file = fopen("appointments.txt", "r");
    if (!file) {
        printf("No saved appointments found.\n");
        return;
    }

    while (fscanf(file, " %49[^,],%19[^,],%9[^\n]\n", 
                  appointments[appointmentCount].name, 
                  appointments[appointmentCount].date, 
                  appointments[appointmentCount].time) != EOF) {
        appointmentCount++;
        if (appointmentCount >= MAX_APPOINTMENTS) break;
    }

    fclose(file);
    printf("Loaded %d appointments from appointments.txt.\n", appointmentCount);
}

void displayMenu() {
    printf("\nAppointment Scheduler\n");
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Delete Appointment\n");
    printf("4. Save Appointments\n");
    printf("5. Load Appointments\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main() {
    appointments = (Appointment*)malloc(MAX_APPOINTMENTS * sizeof(Appointment));
    if (!appointments) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    loadAppointments();
    
    int option;
    do {
        displayMenu();
        scanf("%d", &option);
        
        switch (option) {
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
                saveAppointments();
                break;
            case 5:
                loadAppointments();
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (option != 6);

    free(appointments);
    return 0;
}