//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MINUTES_IN_HOUR 60

typedef struct {
    char name[MAX_NAME_LENGTH];
    int hour;
    int minute;
    int day;
    int month;
    int year;
} Appointment;

void addAppointment(Appointment* appointments, int numAppointments, char* name, int hour, int minute, int day, int month, int year) {
    if (numAppointments >= MAX_APPOINTMENTS) {
        printf("Cannot add more appointments.\n");
        return;
    }

    strcpy(appointments[numAppointments].name, name);
    appointments[numAppointments].hour = hour;
    appointments[numAppointments].minute = minute;
    appointments[numAppointments].day = day;
    appointments[numAppointments].month = month;
    appointments[numAppointments].year = year;

    numAppointments++;
}

void printAppointment(Appointment appointment) {
    printf("%s at %02d:%02d on %02d/%02d/%04d\n", appointment.name, appointment.hour, appointment.minute, appointment.day, appointment.month, appointment.year);
}

void printAppointments(Appointment* appointments, int numAppointments) {
    if (numAppointments == 0) {
        printf("No appointments.\n");
        return;
    }

    printf("Appointments:\n");
    for (int i = 0; i < numAppointments; i++) {
        printAppointment(appointments[i]);
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int numAppointments = 0;

    while (1) {
        printf("1. Add appointment\n2. Print appointments\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_NAME_LENGTH];
            int hour, minute, day, month, year;
            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter hour (0-23): ");
            scanf("%d", &hour);
            printf("Enter minute (0-59): ");
            scanf("%d", &minute);
            printf("Enter day (1-31): ");
            scanf("%d", &day);
            printf("Enter month (1-12): ");
            scanf("%d", &month);
            printf("Enter year (YYYY): ");
            scanf("%d", &year);

            struct tm appointmentTime;
            appointmentTime.tm_hour = hour;
            appointmentTime.tm_min = minute;
            appointmentTime.tm_mday = day;
            appointmentTime.tm_mon = month - 1;
            appointmentTime.tm_year = year - 1900;

            time_t appointmentTimeStamp = mktime(&appointmentTime);

            if (appointmentTimeStamp == -1) {
                printf("Invalid date/time.\n");
            } else {
                addAppointment(appointments, numAppointments, name, hour, minute, day, month, year);
            }

            break;

        case 2:
            printAppointments(appointments, numAppointments);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}