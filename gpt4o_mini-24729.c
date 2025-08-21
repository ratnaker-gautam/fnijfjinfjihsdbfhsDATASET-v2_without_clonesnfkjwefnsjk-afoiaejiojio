//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define NAME_LENGTH 50
#define TIME_LENGTH 10

typedef struct {
    char name[NAME_LENGTH];
    char time[TIME_LENGTH];
} Appointment;

void displayAppointments(Appointment appointments[], int count) {
    if (count == 0) {
        printf("No appointments scheduled! 😱\n");
        return;
    }
    printf("\nScheduled Appointments:\n");
    for (int i = 0; i < count; i++) {
        printf("Appointment %d: %s at %s\n", i + 1, appointments[i].name, appointments[i].time);
    }
}

int addAppointment(Appointment appointments[], int *count) {
    if (*count >= MAX_APPOINTMENTS) {
        printf("Oh no! Appointment limit reached! 😰\n");
        return -1;
    }
    
    Appointment newAppointment;
    printf("Enter Name for Appointment #%d: ", *count + 1);
    scanf(" %[^\n]", newAppointment.name);
    printf("Enter Time for Appointment #%d (hh:mm): ", *count + 1);
    scanf(" %[^\n]", newAppointment.time);

    appointments[*count] = newAppointment;
    (*count)++;
    printf("Appointment for %s at %s added successfully! 🤯\n", newAppointment.name, newAppointment.time);
    return 0;
}

int deleteAppointment(Appointment appointments[], int *count) {
    if (*count == 0) {
        printf("No appointments to delete! 😨\n");
        return -1;
    }
    
    int index;
    printf("Enter the Appointment number to delete (1 to %d): ", *count);
    scanf("%d", &index);
    
    if (index < 1 || index > *count) {
        printf("Invalid Appointment number! 😳\n");
        return -1;
    }
    
    for (int i = index - 1; i < (*count) - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    
    (*count)--;
    printf("Appointment %d deleted successfully! 💥\n", index);
    return 0;
}

void saveAppointments(Appointment appointments[], int count) {
    FILE *file = fopen("appointments.txt", "w");
    if (!file) {
        printf("Could not save appointments! 😱\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", appointments[i].name, appointments[i].time);
    }
    fclose(file);
    printf("Appointments saved to appointments.txt! 📅\n");
}

void loadAppointments(Appointment appointments[], int *count) {
    FILE *file = fopen("appointments.txt", "r");
    if (!file) {
        printf("No appointments found to load! 😬\n");
        return;
    }

    while (fscanf(file, "%49[^,],%9s\n", appointments[*count].name, appointments[*count].time) != EOF) {
        (*count)++;
        if (*count >= MAX_APPOINTMENTS) break;
    }
    fclose(file);
    printf("Loaded %d appointments! 🥳\n", *count);
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    int choice;

    loadAppointments(appointments, &count);

    while (1) {
        printf("\n=== Appointment Scheduler ===\n");
        printf("1. Add Appointment\n");
        printf("2. Delete Appointment\n");
        printf("3. Display Appointments\n");
        printf("4. Save Appointments\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addAppointment(appointments, &count);
                break;
            case 2:
                deleteAppointment(appointments, &count);
                break;
            case 3:
                displayAppointments(appointments, count);
                break;
            case 4:
                saveAppointments(appointments, count);
                break;
            case 5:
                printf("Exiting... Bye! 👋\n");
                exit(0);
            default:
                printf("Invalid option! 😵\n");
                break;
        }
    }

    return 0;
}