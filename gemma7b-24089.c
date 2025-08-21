//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Appointments 10
#define MAX_NAME_LENGTH 20

typedef struct Appointment {
    char name[MAX_NAME_LENGTH];
    int day;
    int month;
    int year;
} Appointment;

Appointment appointments[MAX_Appointments];

void initializeAppointments() {
    for (int i = 0; i < MAX_Appointments; i++) {
        appointments[i].name[0] = '\0';
        appointments[i].day = 0;
        appointments[i].month = 0;
        appointments[i].year = 0;
    }
}

void addAppointment(char *name, int day, int month, int year) {
    int i = 0;
    for (; appointments[i].name[0] != '\0'; i++) {}

    strcpy(appointments[i].name, name);
    appointments[i].day = day;
    appointments[i].month = month;
    appointments[i].year = year;
}

void printAppointments() {
    for (int i = 0; appointments[i].name[0] != '\0'; i++) {
        printf("%s scheduled for %d/%d/%d\n", appointments[i].name, appointments[i].day, appointments[i].month, appointments[i].year);
    }
}

int main() {
    initializeAppointments();

    addAppointment("John Doe", 10, 1, 2023);
    addAppointment("Jane Doe", 15, 2, 2023);
    addAppointment("Bill Smith", 20, 3, 2023);

    printAppointments();

    return 0;
}