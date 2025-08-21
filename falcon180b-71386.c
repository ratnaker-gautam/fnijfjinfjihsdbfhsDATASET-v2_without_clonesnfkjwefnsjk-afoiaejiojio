//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DURATION 120 // in minutes

typedef struct {
    char name[MAX_NAME_LENGTH];
    int duration;
    int start_time;
    int end_time;
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int next_appointment_index = 0;

void init() {
    next_appointment_index = 0;
}

void add_appointment(char* name, int duration) {
    if (next_appointment_index >= MAX_APPOINTMENTS) {
        printf("Error: cannot add more appointments\n");
        return;
    }

    int start_time = 0;
    int end_time = start_time + duration;

    int i;
    for (i = 0; i < next_appointment_index; i++) {
        if (appointments[i].end_time > start_time && appointments[i].end_time < end_time) {
            printf("Error: appointment conflicts with existing appointment\n");
            return;
        }
    }

    strncpy(appointments[next_appointment_index].name, name, MAX_NAME_LENGTH);
    appointments[next_appointment_index].duration = duration;
    appointments[next_appointment_index].start_time = start_time;
    appointments[next_appointment_index].end_time = end_time;

    next_appointment_index++;
}

void print_appointments() {
    printf("Appointments:\n");
    int i;
    for (i = 0; i < next_appointment_index; i++) {
        printf("%s (%d minutes) from %d to %d\n", appointments[i].name, appointments[i].duration, appointments[i].start_time, appointments[i].end_time);
    }
}

int main() {
    init();

    add_appointment("John", 60);
    add_appointment("Jane", 90);
    add_appointment("Bob", 30);

    print_appointments();

    return 0;
}