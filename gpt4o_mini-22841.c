//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    char date[11]; // Format: YYYY-MM-DD
    char time[6];  // Format: HH:MM
} Appointment;

typedef struct {
    Appointment appointments[MAX_APPOINTMENTS];
    int count;
} Scheduler;

void initializeScheduler(Scheduler *scheduler) {
    scheduler->count = 0;
}

void addAppointment(Scheduler *scheduler) {
    if (scheduler->count >= MAX_APPOINTMENTS) {
        printf("Appointment limit reached. Cannot add more appointments.\n");
        return;
    }

    Appointment *newAppt = &scheduler->appointments[scheduler->count];

    printf("Enter name for the appointment: ");
    scanf("%s", newAppt->name);
    
    printf("Enter a description for the appointment: ");
    getchar(); // to consume the newline after name
    fgets(newAppt->description, MAX_DESC_LEN, stdin);
    newAppt->description[strcspn(newAppt->description, "\n")] = 0; // Remove newline character

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", newAppt->date);

    printf("Enter time (HH:MM): ");
    scanf("%s", newAppt->time);

    scheduler->count++;
    printf("Appointment added successfully!\n");
}

void listAppointments(Scheduler *scheduler) {
    if (scheduler->count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < scheduler->count; i++) {
        Appointment *appt = &scheduler->appointments[i];
        printf("%d. %s on %s at %s - %s\n", 
                i + 1, appt->name, appt->date, appt->time, appt->description);
    }
}

void deleteAppointment(Scheduler *scheduler) {
    if (scheduler->count == 0) {
        printf("No appointments to delete.\n");
        return;
    }

    listAppointments(scheduler);
    int index;
    printf("Enter appointment number to delete: ");
    scanf("%d", &index);

    if (index < 1 || index > scheduler->count) {
        printf("Invalid appointment number.\n");
        return;
    }

    // Shift appointments to remove the selected one
    for (int i = index - 1; i < scheduler->count - 1; i++) {
        scheduler->appointments[i] = scheduler->appointments[i + 1];
    }
    scheduler->count--;
    printf("Appointment deleted successfully!\n");
}

void saveAppointments(Scheduler *scheduler) {
    FILE *file = fopen("appointments.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    for (int i = 0; i < scheduler->count; i++) {
        Appointment *appt = &scheduler->appointments[i];
        fprintf(file, "%s|%s|%s|%s\n", 
                appt->name, appt->description, appt->date, appt->time);
    }

    fclose(file);
    printf("Appointments saved to appointments.txt\n");
}

void loadAppointments(Scheduler *scheduler) {
    FILE *file = fopen("appointments.txt", "r");
    if (file == NULL) {
        printf("No saved appointments found.\n");
        return;
    }

    while (fscanf(file, "%[^|]|%[^|]|%[^|]|%s\n", 
                  scheduler->appointments[scheduler->count].name,
                  scheduler->appointments[scheduler->count].description,
                  scheduler->appointments[scheduler->count].date,
                  scheduler->appointments[scheduler->count].time) != EOF) {
        scheduler->count++;
    }

    fclose(file);
    printf("Loaded %d appointments from appointments.txt\n", scheduler->count);
}

int main() {
    Scheduler scheduler;
    initializeScheduler(&scheduler);
    loadAppointments(&scheduler);

    int choice;

    do {
        printf("\nAppointment Scheduler:\n");
        printf("1. Add Appointment\n");
        printf("2. List Appointments\n");
        printf("3. Delete Appointment\n");
        printf("4. Save Appointments\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addAppointment(&scheduler);
                break;
            case 2:
                listAppointments(&scheduler);
                break;
            case 3:
                deleteAppointment(&scheduler);
                break;
            case 4:
                saveAppointments(&scheduler);
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}