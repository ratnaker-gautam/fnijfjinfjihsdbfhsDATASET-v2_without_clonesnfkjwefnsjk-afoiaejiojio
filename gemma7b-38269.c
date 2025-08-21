//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Appointments 10

typedef struct Appointment {
    char name[50];
    char date[20];
    char time[20];
    int id;
} Appointment;

Appointment appointments[MAX_Appointments];

void initializeAppointments() {
    for (int i = 0; i < MAX_Appointments; i++) {
        appointments[i].id = -1;
    }
}

int createAppointment(char *name, char *date, char *time) {
    for (int i = 0; i < MAX_Appointments; i++) {
        if (appointments[i].id == -1) {
            appointments[i].id = i;
            strcpy(appointments[i].name, name);
            strcpy(appointments[i].date, date);
            strcpy(appointments[i].time, time);
            return i;
        }
    }

    return -1;
}

void printAppointments() {
    for (int i = 0; i < MAX_Appointments; i++) {
        if (appointments[i].id != -1) {
            printf("Name: %s\n", appointments[i].name);
            printf("Date: %s\n", appointments[i].date);
            printf("Time: %s\n", appointments[i].time);
            printf("\n");
        }
    }
}

int main() {
    initializeAppointments();

    createAppointment("John Doe", "2023-04-01", "10:00");
    createAppointment("Jane Doe", "2023-04-02", "12:00");
    createAppointment("Peter Pan", "2023-04-03", "14:00");

    printAppointments();

    return 0;
}