//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_APPOINTMENTS 10

typedef struct Appointment {
    char name[50];
    int start_time;
    int end_time;
} Appointment;

Appointment schedule[MAX_APPOINTMENTS];
int num_appointments = 0;

bool is_appointment_valid(int start, int end) {
    for (int i = 0; i < num_appointments; ++i) {
        Appointment *appt = &schedule[i];
        if (end < appt->start_time || start > appt->end_time)
            continue;
        if (start >= appt->start_time && end <= appt->end_time)
            return false;
    }
    return true;
}

void add_appointment(const char *name, int start_time, int end_time) {
    if (!is_appointment_valid(start_time, end_time)) {
        printf("Error: Appointment overlaps with existing appointment\n");
        return;
    }
    if (num_appointments == MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached\n");
        return;
    }

    strcpy(schedule[num_appointments].name, name);
    schedule[num_appointments].start_time = start_time;
    schedule[num_appointments].end_time = end_time;
    ++num_appointments;
}

int main() {
    add_appointment("Doctor", 9 * 60, 11 * 60);
    add_appointment("Interview", 14 * 60, 16 * 60);
    add_appointment("Lunch", 12 * 60, 14 * 60); // This should cause an error

    for (int i = 0; i < num_appointments; ++i) {
        Appointment *appt = &schedule[i];
        printf("Appointment %d: %s (%d-%d)\n", i+1, appt->name, appt->start_time, appt->end_time);
    }

    return 0;
}