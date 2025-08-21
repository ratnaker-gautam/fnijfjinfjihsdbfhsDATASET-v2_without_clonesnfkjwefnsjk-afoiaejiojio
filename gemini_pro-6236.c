//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_APPOINTMENTS 100

typedef struct Appointment {
    char *description;
    int day;
    int month;
    int year;
    int hour;
    int minute;
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int numAppointments = 0;

void addAppointment(char *description, int day, int month, int year, int hour, int minute) {
    if (numAppointments == MAX_APPOINTMENTS) {
        printf("Sorry, the appointment book is full.\n");
        return;
    }

    Appointment newAppointment;
    newAppointment.description = description;
    newAppointment.day = day;
    newAppointment.month = month;
    newAppointment.year = year;
    newAppointment.hour = hour;
    newAppointment.minute = minute;

    appointments[numAppointments++] = newAppointment;
}

void printAppointments() {
    for (int i = 0; i < numAppointments; i++) {
        printf("%s: %d/%d/%d %d:%d\n", appointments[i].description, appointments[i].day, appointments[i].month, appointments[i].year, appointments[i].hour, appointments[i].minute);
    }
}

int main() {
    addAppointment("Doctor's appointment", 15, 3, 2023, 10, 0);
    addAppointment("Dentist appointment", 20, 4, 2023, 11, 30);
    addAppointment("Haircut", 25, 4, 2023, 14, 0);

    printAppointments();

    return 0;
}