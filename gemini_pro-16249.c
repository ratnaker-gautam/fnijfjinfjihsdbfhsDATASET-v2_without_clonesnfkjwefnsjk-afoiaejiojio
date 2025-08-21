//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
    char date[20];
    char time[20];
    char notes[100];
} appointment_t;

appointment_t appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_appointment(appointment_t *appointment) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Appointment book is full.\n");
        return;
    }

    appointments[num_appointments] = *appointment;
    num_appointments++;
}

void print_appointment(appointment_t *appointment) {
    printf("Name: %s\n", appointment->name);
    printf("Phone: %s\n", appointment->phone);
    printf("Email: %s\n", appointment->email);
    printf("Date: %s\n", appointment->date);
    printf("Time: %s\n", appointment->time);
    printf("Notes: %s\n", appointment->notes);
}

void print_all_appointments() {
    for (int i = 0; i < num_appointments; i++) {
        print_appointment(&appointments[i]);
        printf("\n");
    }
}

void find_appointment_by_name(char *name) {
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            print_appointment(&appointments[i]);
            return;
        }
    }

    printf("Error: No appointment found for %s.\n", name);
}

void delete_appointment_by_name(char *name) {
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            for (int j = i; j < num_appointments - 1; j++) {
                appointments[j] = appointments[j + 1];
            }

            num_appointments--;
            return;
        }
    }

    printf("Error: No appointment found for %s.\n", name);
}

int main() {
    appointment_t appointment1 = {"John Doe", "123-456-7890", "john.doe@example.com", "2023-03-08", "10:00 AM", "Notes for John Doe's appointment."};
    add_appointment(&appointment1);

    appointment_t appointment2 = {"Jane Doe", "123-456-7891", "jane.doe@example.com", "2023-03-09", "11:00 AM", "Notes for Jane Doe's appointment."};
    add_appointment(&appointment2);

    print_all_appointments();

    find_appointment_by_name("John Doe");

    delete_appointment_by_name("John Doe");

    print_all_appointments();

    return 0;
}