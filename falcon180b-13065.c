//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

struct Appointment {
    char name[50];
    int day;
    int month;
    int year;
    int hour;
    int minute;
};

void addAppointment(struct Appointment* appointments, int index, char* name, int day, int month, int year, int hour, int minute) {
    strcpy(appointments[index].name, name);
    appointments[index].day = day;
    appointments[index].month = month;
    appointments[index].year = year;
    appointments[index].hour = hour;
    appointments[index].minute = minute;
}

void printAppointment(struct Appointment appointment) {
    printf("Name: %s\n", appointment.name);
    printf("Day: %d\n", appointment.day);
    printf("Month: %d\n", appointment.month);
    printf("Year: %d\n", appointment.year);
    printf("Hour: %d\n", appointment.hour);
    printf("Minute: %d\n\n", appointment.minute);
}

void printAppointments(struct Appointment* appointments, int count) {
    printf("Appointments:\n");
    for (int i = 0; i < count; i++) {
        printAppointment(appointments[i]);
    }
}

int main() {
    struct Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;

    srand(time(NULL));

    while (count < MAX_APPOINTMENTS) {
        int index = rand() % MAX_APPOINTMENTS;
        if (index >= count) {
            char name[50];
            sprintf(name, "Appointment %d", count + 1);
            addAppointment(appointments, index, name, rand() % 31 + 1, rand() % 12 + 1, rand() % 100 + 2000, rand() % 24, rand() % 60);
            count++;
        }
    }

    printf("Total appointments: %d\n", count);
    printAppointments(appointments, count);

    return 0;
}