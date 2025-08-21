//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define APPT_SIZE 50

// Struct for an appointment
typedef struct {
    char name[30];
    int start_time;
    int end_time;
} Appointment;

// Struct for the scheduler
typedef struct {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments;
} Scheduler;

// Function to check if the scheduler has enough capacity for a new appointment
int can_schedule(Scheduler* scheduler, int start_time, int end_time) {
    for (int i = 0; i < scheduler->num_appointments; i++) {
        Appointment current = scheduler->appointments[i];
        if ((start_time >= current.start_time && start_time < current.end_time) ||
            (end_time > current.start_time && end_time <= current.end_time)) {
            return 0;
        }
    }
    return 1;
}

// Function to add a new appointment to the scheduler
void add_appointment(Scheduler* scheduler, char* name, int start_time, int end_time) {
    if (scheduler->num_appointments < MAX_APPOINTMENTS && can_schedule(scheduler, start_time, end_time)) {
        Appointment new_appointment = {name, start_time, end_time};
        scheduler->appointments[scheduler->num_appointments++] = new_appointment;
    } else {
        printf("Could not schedule appointment: calendar is full\n");
    }
}

// Function to print the scheduler's current appointments
void print_schedule(Scheduler scheduler) {
    printf("Schedule:\n");
    for (int i = 0; i < scheduler.num_appointments; i++) {
        Appointment current = scheduler.appointments[i];
        printf("%s: %d:%d - %d:%d\n", current.name, current.start_time/60, current.start_time%60, current.end_time/60, current.end_time%60);
    }
}

int main() {
    Scheduler scheduler = {.num_appointments = 0};

    // Sample appointments
    add_appointment(&scheduler, "John Doe", 10, 12);
    add_appointment(&scheduler, "Jane Doe", 14, 16);
    add_appointment(&scheduler, "Bob Smith", 11, 13); // This should fail

    print_schedule(scheduler);

    return 0;
}