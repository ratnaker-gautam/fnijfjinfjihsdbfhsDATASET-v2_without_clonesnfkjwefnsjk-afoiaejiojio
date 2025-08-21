//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct appointment {
    char name[50];
    char date[20];
    char time[20];
    // Add any other relevant details here
} appointment;

typedef struct appointments_list {
    appointment appointments[MAX_APPOINTMENTS];
    int num_appointments;
} appointments_list;

void add_appointment(appointments_list *alist, char *name, char *date, char *time) {
    if (alist->num_appointments < MAX_APPOINTMENTS) {
        strcpy(alist->appointments[alist->num_appointments].name, name);
        strcpy(alist->appointments[alist->num_appointments].date, date);
        strcpy(alist->appointments[alist->num_appointments].time, time);
        alist->num_appointments++;
    }
}

void delete_appointment(appointments_list *alist, char *name) {
    for (int i = 0; i < alist->num_appointments; i++) {
        if (strcmp(alist->appointments[i].name, name) == 0) {
            for (int j = i; j < alist->num_appointments - 1; j++) {
                alist->appointments[j] = alist->appointments[j + 1];
            }
            alist->num_appointments--;
            break;
        }
    }
}

void display_appointments(appointments_list *alist) {
    printf("Appointments:\n");
    for (int i = 0; i < alist->num_appointments; i++) {
        printf("Name: %s, Date: %s, Time: %s\n", alist->appointments[i].name, alist->appointments[i].date, alist->appointments[i].time);
    }
}

int search_appointment(appointments_list *alist, char *name) {
    for (int i = 0; i < alist->num_appointments; i++) {
        if (strcmp(alist->appointments[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_appointments(appointments_list *alist) {
    printf("Appointments:\n");
    for (int i = 0; i < alist->num_appointments; i++) {
        printf("Name: %s, Date: %s, Time: %s\n", alist->appointments[i].name, alist->appointments[i].date, alist->appointments[i].time);
    }
}

int main() {
    appointments_list alist;
    alist.num_appointments = 0;

    // Add appointments
    add_appointment(&alist, "John Doe", "2022-01-01", "10:00 AM");
    add_appointment(&alist, "Jane Smith", "2022-01-02", "11:00 AM");
    add_appointment(&alist, "Bob Johnson", "2022-01-03", "12:00 PM");

    // Display appointments
    display_appointments(&alist);

    // Search for an appointment
    if (search_appointment(&alist, "John Doe")) {
        printf("Found appointment for John Doe\n");
    } else {
        printf("No appointment found for John Doe\n");
    }

    // Display appointments again
    display_appointments(&alist);

    return 0;
}