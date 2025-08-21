//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Appointment {
    char *name;
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int duration;
};

struct Appointment *createAppointment(char *name, int day, int month, int year, int hour, int minute, int duration) {
    struct Appointment *appointment = malloc(sizeof(struct Appointment));
    appointment->name = malloc(strlen(name) + 1);
    strcpy(appointment->name, name);
    appointment->day = day;
    appointment->month = month;
    appointment->year = year;
    appointment->hour = hour;
    appointment->minute = minute;
    appointment->duration = duration;
    return appointment;
}

void printAppointment(struct Appointment *appointment) {
    printf("%s, %d/%d/%d, %d:%02d, %d minutes\n", appointment->name, appointment->day, appointment->month, appointment->year, appointment->hour, appointment->minute, appointment->duration);
}

int main() {
    struct Appointment *appointments[10];
    int numAppointments = 0;

    while (1) {
        printf("1. Add an appointment\n");
        printf("2. Print all appointments\n");
        printf("3. Quit\n");
        printf("> ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[100];
                int day, month, year, hour, minute, duration;

                printf("Name: ");
                scanf("%s", name);

                printf("Day: ");
                scanf("%d", &day);

                printf("Month: ");
                scanf("%d", &month);

                printf("Year: ");
                scanf("%d", &year);

                printf("Hour: ");
                scanf("%d", &hour);

                printf("Minute: ");
                scanf("%d", &minute);

                printf("Duration: ");
                scanf("%d", &duration);

                appointments[numAppointments++] = createAppointment(name, day, month, year, hour, minute, duration);
                break;

            case 2:
                for (int i = 0; i < numAppointments; i++) {
                    printAppointment(appointments[i]);
                }
                break;

            case 3:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}