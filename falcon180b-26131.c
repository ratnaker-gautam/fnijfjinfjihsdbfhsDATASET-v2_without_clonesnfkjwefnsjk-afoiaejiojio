//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    time_t appointment_time;
} Appointment;

int main() {
    int choice, num_appointments = 0;
    char file_name[MAX_NAME_LENGTH];
    Appointment appointments[MAX_APPOINTMENTS];

    printf("Welcome to the Appointment Scheduler!\n");
    printf("Please enter a file name to save appointments to:\n");
    scanf("%s", file_name);

    while (1) {
        printf("\nPlease choose an option:\n");
        printf("1. Add an appointment\n");
        printf("2. Remove an appointment\n");
        printf("3. View appointments\n");
        printf("4. Save appointments to file\n");
        printf("5. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (num_appointments >= MAX_APPOINTMENTS) {
                    printf("Sorry, the maximum number of appointments has been reached.\n");
                } else {
                    printf("Please enter the appointment details:\n");
                    printf("Name: ");
                    scanf("%s", appointments[num_appointments].name);
                    printf("Phone number: ");
                    scanf("%s", appointments[num_appointments].phone_number);
                    printf("Email: ");
                    scanf("%s", appointments[num_appointments].email);
                    printf("Appointment time (YYYY-MM-DD HH:MM:SS): ");
                    scanf("%s", appointments[num_appointments].appointment_time);
                    num_appointments++;
                }
                break;
            case 2:
                if (num_appointments == 0) {
                    printf("Sorry, there are no appointments to remove.\n");
                } else {
                    printf("Please enter the name of the appointment to remove:\n");
                    scanf("%s", appointments[num_appointments - 1].name);
                    num_appointments--;
                }
                break;
            case 3:
                if (num_appointments == 0) {
                    printf("Sorry, there are no appointments to view.\n");
                } else {
                    printf("\nAppointments:\n");
                    for (int i = 0; i < num_appointments; i++) {
                        printf("%s\n", appointments[i].name);
                    }
                }
                break;
            case 4:
                FILE *file = fopen(file_name, "w");
                if (file == NULL) {
                    printf("Error: could not open file.\n");
                } else {
                    for (int i = 0; i < num_appointments; i++) {
                        fprintf(file, "%s %s %s %s\n",
                            appointments[i].name,
                            appointments[i].phone_number,
                            appointments[i].email,
                            ctime(&appointments[i].appointment_time));
                    }
                    fclose(file);
                    printf("Appointments saved to %s.\n", file_name);
                }
                break;
            case 5:
                printf("Thank you for using the Appointment Scheduler!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}