//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: post-apocalyptic
// Post-Apocalyptic Appointment Scheduler

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    int year;
    int month;
    int day;
    int hour;
    int minute;
} Appointment;

void print_appointment(Appointment appointment) {
    printf("Name: %s\n", appointment.name);
    printf("Phone number: %s\n", appointment.phone_number);
    printf("Date: %d/%d/%d %d:%d\n", appointment.year, appointment.month, appointment.day, appointment.hour, appointment.minute);
}

void add_appointment(Appointment appointments[], int *num_appointments, Appointment appointment) {
    appointments[*num_appointments] = appointment;
    *num_appointments = *num_appointments + 1;
}

void remove_appointment(Appointment appointments[], int *num_appointments, int index) {
    for (int i = index; i < *num_appointments - 1; i++) {
        appointments[i] = appointments[i + 1];
    }
    *num_appointments = *num_appointments - 1;
}

void edit_appointment(Appointment appointments[], int *num_appointments, int index, Appointment appointment) {
    appointments[index] = appointment;
}

int find_appointment(Appointment appointments[], int num_appointments, char *name) {
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_appointments(Appointment appointments[], int num_appointments) {
    for (int i = 0; i < num_appointments; i++) {
        print_appointment(appointments[i]);
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    Appointment appointment1;
    strcpy(appointment1.name, "John Doe");
    strcpy(appointment1.phone_number, "555-1234");
    appointment1.year = 2023;
    appointment1.month = 2;
    appointment1.day = 28;
    appointment1.hour = 10;
    appointment1.minute = 0;

    Appointment appointment2;
    strcpy(appointment2.name, "Jane Doe");
    strcpy(appointment2.phone_number, "555-5678");
    appointment2.year = 2023;
    appointment2.month = 2;
    appointment2.day = 28;
    appointment2.hour = 11;
    appointment2.minute = 0;

    add_appointment(appointments, &num_appointments, appointment1);
    add_appointment(appointments, &num_appointments, appointment2);

    print_appointments(appointments, num_appointments);

    int index = find_appointment(appointments, num_appointments, "John Doe");
    if (index != -1) {
        printf("Found appointment for John Doe\n");
        print_appointment(appointments[index]);
    }

    return 0;
}