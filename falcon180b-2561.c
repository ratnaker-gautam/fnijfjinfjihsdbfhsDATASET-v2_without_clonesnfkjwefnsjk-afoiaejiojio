//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_DAYS 7

struct Appointment {
    char name[50];
    int day;
    int hour;
    int minute;
};

void addAppointment(struct Appointment* appointments, int numAppointments, char* name, int day, int hour, int minute) {
    for (int i = 0; i < numAppointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            printf("Appointment already exists.\n");
            return;
        }
    }

    appointments[numAppointments].name[0] = '\0';
    strcat(appointments[numAppointments].name, name);
    appointments[numAppointments].day = day;
    appointments[numAppointments].hour = hour;
    appointments[numAppointments].minute = minute;

    numAppointments++;
}

void displayAppointments(struct Appointment* appointments, int numAppointments) {
    printf("Appointments:\n");

    for (int i = 0; i < numAppointments; i++) {
        printf("%s - %02d:%02d - %02d/%02d/%04d\n", appointments[i].name, appointments[i].hour, appointments[i].minute, appointments[i].day, appointments[i].day % 7 + 1, (2000 + appointments[i].day / 7) % 100);
    }
}

int main() {
    struct Appointment appointments[MAX_APPOINTMENTS];
    int numAppointments = 0;

    while (1) {
        printf("Cyberpunk Appointment Scheduler\n");
        printf("1. Add appointment\n2. Display appointments\n3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[50];
            int day, hour, minute;

            printf("Enter name: ");
            scanf("%s", name);

            printf("Enter day (1-7): ");
            scanf("%d", &day);

            printf("Enter hour (0-23): ");
            scanf("%d", &hour);

            printf("Enter minute (0-59): ");
            scanf("%d", &minute);

            addAppointment(appointments, numAppointments, name, day, hour, minute);
            break;

        case 2:
            displayAppointments(appointments, numAppointments);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}