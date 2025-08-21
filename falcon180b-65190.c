//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    time_t appointment_time;
} Appointment;

void add_appointment(Appointment* appointments, int num_appointments, char* name, char* phone, char* email, time_t appointment_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more than %d appointments.\n", MAX_APPOINTMENTS);
        return;
    }

    strncpy(appointments[num_appointments].name, name, MAX_NAME_LENGTH);
    strncpy(appointments[num_appointments].phone, phone, MAX_PHONE_LENGTH);
    strncpy(appointments[num_appointments].email, email, MAX_EMAIL_LENGTH);
    appointments[num_appointments].appointment_time = appointment_time;

    num_appointments++;
}

void print_appointments(Appointment* appointments, int num_appointments) {
    printf("Upcoming Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        struct tm* appointment_tm = localtime(&(appointments[i].appointment_time));
        char appointment_date[80];
        strftime(appointment_date, 80, "%Y-%m-%d %H:%M:%S", appointment_tm);

        printf("%s - %s (%s)\n", appointments[i].name, appointment_date, appointments[i].phone);
    }
}

void main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "John Doe", "555-1234", "johndoe@example.com", 1638406400);
    add_appointment(appointments, num_appointments, "Jane Smith", "555-5678", "janesmith@example.com", 1638406700);

    print_appointments(appointments, num_appointments);
}