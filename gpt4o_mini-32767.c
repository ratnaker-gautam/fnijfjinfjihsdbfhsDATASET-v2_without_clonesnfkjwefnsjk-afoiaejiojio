//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: satisfied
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
    char description[NAME_SIZE];
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int appointment_count = 0;

// Function prototypes
void add_appointment();
void view_appointments();
void save_appointments_to_file();
void load_appointments_from_file();
void clear_appt_list();
int is_date_valid(const char *date);
int is_time_valid(const char *time);
void display_menu();

int main() {
    load_appointments_from_file();
    
    int choice;
    
    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume the newline character
        
        switch(choice) {
            case 1:
                add_appointment();
                break;
            case 2:
                view_appointments();
                break;
            case 3:
                save_appointments_to_file();
                break;
            case 4:
                clear_appt_list();
                break;
            case 5:
                printf("Exiting the program. Have a great day!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while(choice != 5);
    
    return 0;
}

void display_menu() {
    printf("\n--- Appointment Scheduler ---\n");
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("3. Save Appointments to File\n");
    printf("4. Clear Appointment List\n");
    printf("5. Exit\n");
}

void add_appointment() {
    if (appointment_count >= MAX_APPOINTMENTS) {
        printf("Appointment list is full. Cannot add more appointments.\n");
        return;
    }

    Appointment new_appt;
    
    printf("Enter appointment date (YYYY-MM-DD): ");
    fgets(new_appt.date, DATE_SIZE, stdin);
    new_appt.date[strcspn(new_appt.date, "\n")] = 0; // Remove newline character
    
    if (!is_date_valid(new_appt.date)) {
        printf("Invalid date format. Please use YYYY-MM-DD.\n");
        return;
    }
    
    printf("Enter appointment time (HH:MM): ");
    fgets(new_appt.time, TIME_SIZE, stdin);
    new_appt.time[strcspn(new_appt.time, "\n")] = 0; // Remove newline character
    
    if (!is_time_valid(new_appt.time)) {
        printf("Invalid time format. Please use HH:MM.\n");
        return;
    }

    printf("Enter appointment description: ");
    fgets(new_appt.description, NAME_SIZE, stdin);
    new_appt.description[strcspn(new_appt.description, "\n")] = 0; // Remove newline character

    appointments[appointment_count++] = new_appt;
    printf("Appointment added successfully!\n");
}

void view_appointments() {
    printf("\n--- Your Appointments ---\n");
    if (appointment_count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }
    for (int i = 0; i < appointment_count; i++) {
        printf("Appointment %d: Date: %s, Time: %s, Description: %s\n",
               i + 1, appointments[i].date, appointments[i].time, appointments[i].description);
    }
}

void save_appointments_to_file() {
    FILE *file = fopen("appointments.txt", "w");
    if (file == NULL) {
        printf("Error saving appointments to file.\n");
        return;
    }
    for (int i = 0; i < appointment_count; i++) {
        fprintf(file, "%s %s %s\n", appointments[i].date, appointments[i].time, appointments[i].description);
    }
    fclose(file);
    printf("Appointments saved successfully!\n");
}

void load_appointments_from_file() {
    FILE *file = fopen("appointments.txt", "r");
    if (file == NULL) {
        return; // No file found, that's fine for the first run
    }
    
    while (fscanf(file, "%s %s %[^\n]", 
                  appointments[appointment_count].date, 
                  appointments[appointment_count].time, 
                  appointments[appointment_count].description) == 3) {
        appointment_count++;
    }
    fclose(file);
}

void clear_appt_list() {
    appointment_count = 0;
    printf("All appointments cleared.\n");
}

int is_date_valid(const char *date) {
    if (sscanf(date, "%4d-%2d-%2d", NULL, NULL, NULL) != 3) {
        return 0; // Incorrect format
    }
    return 1; // Valid date format
}

int is_time_valid(const char *time) {
    if (sscanf(time, "%2d:%2d", NULL, NULL) != 2) {
        return 0; // Incorrect format
    }
    return 1; // Valid time format
}