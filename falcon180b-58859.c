//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

struct appointment {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    time_t start_time;
    time_t end_time;
};

void add_appointment(struct appointment* appointments, int num_appointments, char* name, char* email, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached\n");
        return;
    }

    struct appointment new_appointment = {
       .name = name,
       .email = email,
       .start_time = start_time,
       .end_time = end_time
    };

    appointments[num_appointments] = new_appointment;
    num_appointments++;
}

void print_appointments(struct appointment* appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s (%s) - %s to %s\n", appointments[i].name, appointments[i].email, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
    }
}

int main() {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "John Doe", "john@example.com", 1609459200, 1609462800); // November 1, 2020 12:00 PM to 1:00 PM
    add_appointment(appointments, num_appointments, "Jane Smith", "jane@example.com", 1609466400, 1609469600); // November 1, 2020 2:00 PM to 3:00 PM

    print_appointments(appointments, num_appointments);

    return 0;
}