//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_APPOINTMENTS 1000 // maximum number of appointments
#define MAX_NAME_LENGTH 50 // maximum length of name
#define MAX_DESCRIPTION_LENGTH 100 // maximum length of description
#define MAX_DURATION 24*60*60 // maximum duration of an appointment in seconds

// structure to hold appointment information
typedef struct {
    char name[MAX_NAME_LENGTH]; // name of appointment
    char description[MAX_DESCRIPTION_LENGTH]; // description of appointment
    time_t start_time; // start time of appointment
    int duration; // duration of appointment in seconds
} Appointment;

// function to compare appointments by start time
int compare_appointments(const void *a, const void *b) {
    const Appointment *appointment1 = a;
    const Appointment *appointment2 = b;
    return difftime(appointment1->start_time, appointment2->start_time);
}

// function to print appointments
void print_appointments(Appointment *appointments, int num_appointments) {
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s (%.2f hours)\n", appointments[i].name, appointments[i].description, (float)appointments[i].duration / 3600);
    }
}

// function to schedule appointments
void schedule_appointments(Appointment *appointments, int num_appointments) {
    qsort(appointments, num_appointments, sizeof(Appointment), compare_appointments); // sort appointments by start time
    for (int i = 0; i < num_appointments; i++) {
        printf("Scheduling %s at %s\n", appointments[i].name, ctime(&appointments[i].start_time));
    }
}

int main() {
    // example appointments
    Appointment appointments[] = {
        {"Meeting", "Discuss project progress", 1620150400, 3600},
        {"Lunch", "Eat food", 1620157000, 1800},
        {"Gym", "Workout", 1620163400, 120},
        {"Dinner", "Eat more food", 1620170400, 1800}
    };
    int num_appointments = sizeof(appointments) / sizeof(Appointment);

    // schedule appointments
    schedule_appointments(appointments, num_appointments);

    return 0;
}