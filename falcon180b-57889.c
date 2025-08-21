//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_LENGTH 50

typedef struct {
    char name[MAX_APPOINTMENT_LENGTH];
    int year;
    int month;
    int day;
    int hour;
    int minute;
} appointment;

void add_appointment(appointment *appointments, int num_appointments, char *name, int year, int month, int day, int hour, int minute) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: maximum number of appointments reached.\n");
        return;
    }

    strncpy(appointments[num_appointments].name, name, MAX_APPOINTMENT_LENGTH);
    appointments[num_appointments].year = year;
    appointments[num_appointments].month = month;
    appointments[num_appointments].day = day;
    appointments[num_appointments].hour = hour;
    appointments[num_appointments].minute = minute;

    num_appointments++;
}

void display_appointments(appointment *appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s on %04d-%02d-%02d %02d:%02d\n", appointments[i].name, appointments[i].year, appointments[i].month, appointments[i].day, appointments[i].hour, appointments[i].minute);
    }
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Dentist appointment", 2021, 6, 15, 10, 0);
    add_appointment(appointments, num_appointments, "Meeting with boss", 2021, 6, 17, 14, 30);
    add_appointment(appointments, num_appointments, "Lunch with friends", 2021, 6, 19, 12, 0);

    display_appointments(appointments, num_appointments);

    return 0;
}