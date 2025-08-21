//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
} appointment;

void add_appointment(appointment *calendar, int num_appointments, char *name, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Sorry, the calendar is full.\n");
        return;
    }

    strcpy(calendar[num_appointments].name, name);
    calendar[num_appointments].start_time = start_time;
    calendar[num_appointments].end_time = end_time;

    num_appointments++;
}

void display_appointments(appointment *calendar, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s: %s - %s\n", calendar[i].name, ctime(&calendar[i].start_time), ctime(&calendar[i].end_time));
    }
}

int main() {
    appointment calendar[MAX_APPOINTMENTS];
    int num_appointments = 0;

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add an appointment\n");
        printf("2. Display appointments\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_NAME_LENGTH];
            time_t start_time, end_time;

            printf("Enter appointment name (max %d characters): ", MAX_NAME_LENGTH - 1);
            scanf("%s", name);

            printf("Enter start time (YYYY-MM-DD HH:MM:SS): ");
            scanf("%s", ctime(&start_time));

            printf("Enter end time (YYYY-MM-DD HH:MM:SS): ");
            scanf("%s", ctime(&end_time));

            add_appointment(calendar, num_appointments, name, start_time, end_time);
            break;

        case 2:
            display_appointments(calendar, num_appointments);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}