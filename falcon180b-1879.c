//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MIN_DATE 0
#define MAX_DATE 9999

typedef struct {
    char name[MAX_NAME_LENGTH];
    int date;
    int time;
} Appointment;

int main() {
    int numAppointments, i;
    Appointment appointments[MAX_APPOINTMENTS];
    char input[MAX_NAME_LENGTH];
    time_t now;

    // Get the current date and time
    time(&now);
    struct tm *today = localtime(&now);

    // Initialize the appointment array
    for (i = 0; i < MAX_APPOINTMENTS; i++) {
        appointments[i].date = -1;
        appointments[i].time = -1;
    }

    printf("Welcome to the Appointment Scheduler!\n");
    printf("Please enter your name (up to %d characters): ", MAX_NAME_LENGTH);
    scanf("%s", input);
    printf("Hello, %s!\n", input);

    // Main loop of the program
    while (1) {
        printf("\nPlease choose an option:\n");
        printf("1. Schedule an appointment\n");
        printf("2. View appointments\n");
        printf("3. Exit\n");
        scanf("%d", &numAppointments);

        switch (numAppointments) {
        case 1:
            // Schedule an appointment
            printf("\nPlease enter the date (YYYY-MM-DD): ");
            scanf("%d", &appointments[numAppointments].date);

            printf("Please enter the time (HH:MM): ");
            scanf("%d", &appointments[numAppointments].time);

            printf("Appointment scheduled for %s at %s.\n",
                    ctime(&appointments[numAppointments].date),
                    ctime(&appointments[numAppointments].time));

            break;

        case 2:
            // View appointments
            printf("\nAppointments:\n");
            for (i = 0; i < MAX_APPOINTMENTS; i++) {
                if (appointments[i].date!= -1) {
                    printf("%s - %s at %s\n",
                            appointments[i].name,
                            ctime(&appointments[i].date),
                            ctime(&appointments[i].time));
                }
            }

            break;

        case 3:
            // Exit the program
            exit(0);

        default:
            // Invalid input
            printf("\nInvalid option. Please try again.\n");
        }
    }

    return 0;
}