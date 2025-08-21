//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    int day;
    int month;
    int year;
    int hour;
    int minute;
} Appointment;

void add_appointment(Appointment* appointments, int num_appointments, char* name, char* phone_number, int day, int month, int year, int hour, int minute) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more than %d appointments.\n", MAX_APPOINTMENTS);
        return;
    }

    strcpy(appointments[num_appointments].name, name);
    strcpy(appointments[num_appointments].phone_number, phone_number);
    appointments[num_appointments].day = day;
    appointments[num_appointments].month = month;
    appointments[num_appointments].year = year;
    appointments[num_appointments].hour = hour;
    appointments[num_appointments].minute = minute;

    num_appointments++;
}

void display_appointments(Appointment* appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s (%s) - %d/%d/%d %d:%d\n", appointments[i].name, appointments[i].phone_number, appointments[i].day, appointments[i].month, appointments[i].year, appointments[i].hour, appointments[i].minute);
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "John Smith", "555-1234", 1, 1, 2022, 9, 0);
    add_appointment(appointments, num_appointments, "Jane Doe", "555-5678", 2, 1, 2022, 15, 30);

    display_appointments(appointments, num_appointments);

    return 0;
}