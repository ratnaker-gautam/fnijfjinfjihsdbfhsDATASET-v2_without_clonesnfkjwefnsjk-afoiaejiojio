//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    time_t start_time;
    time_t end_time;
} appointment_t;

int num_appointments = 0;
appointment_t appointments[MAX_APPOINTMENTS];

void add_appointment(char *name, char *description, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more than %d appointments.\n", MAX_APPOINTMENTS);
        return;
    }

    strncpy(appointments[num_appointments].name, name, MAX_NAME_LEN);
    strncpy(appointments[num_appointments].description, description, MAX_DESC_LEN);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;

    num_appointments++;
}

void print_appointments() {
    if (num_appointments == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s\n", appointments[i].name, appointments[i].description);
        printf("Start time: %s\n", ctime(&appointments[i].start_time));
        printf("End time: %s\n\n", ctime(&appointments[i].end_time));
    }
}

int main() {
    add_appointment("Meeting with boss", "Discuss project progress", 1610435200, 1610440800);
    add_appointment("Lunch with friends", "Catch up over food", 1610446400, 1610452800);
    add_appointment("Doctor's appointment", "Annual check-up", 1610464000, 1610471200);

    print_appointments();

    return 0;
}