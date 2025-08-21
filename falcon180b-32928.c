//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t start_time;
    time_t end_time;
} appointment;

void add_appointment(appointment* appointments, int num_appointments, char* name, char* description, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }
    strncpy(appointments[num_appointments].name, name, MAX_NAME_LENGTH);
    strncpy(appointments[num_appointments].description, description, MAX_DESCRIPTION_LENGTH);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;
    num_appointments++;
}

void print_appointment(appointment appointment) {
    printf("Name: %s\n", appointment.name);
    printf("Description: %s\n", appointment.description);
    printf("Start Time: %s\n", ctime(&appointment.start_time));
    printf("End Time: %s\n", ctime(&appointment.end_time));
    printf("\n");
}

void print_appointments(appointment* appointments, int num_appointments) {
    for (int i = 0; i < num_appointments; i++) {
        print_appointment(appointments[i]);
    }
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Meeting with Boss", "Discuss project progress", 1638419200, 1638422800);
    add_appointment(appointments, num_appointments, "Lunch with Friends", "Catch up over food", 1638426400, 1638429200);
    add_appointment(appointments, num_appointments, "Doctor's Appointment", "Annual check-up", 1638433600, 1638437200);

    print_appointments(appointments, num_appointments);

    return 0;
}