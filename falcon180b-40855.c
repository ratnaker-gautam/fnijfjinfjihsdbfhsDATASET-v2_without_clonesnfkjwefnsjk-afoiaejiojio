//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

// Appointment structure
typedef struct {
    char name[50];
    time_t start_time;
    time_t end_time;
} Appointment;

// Function to compare two appointments based on their start times
int compare_appointments(const void *a, const void *b) {
    const Appointment *appointment_a = (const Appointment *)a;
    const Appointment *appointment_b = (const Appointment *)b;

    return difftime(appointment_a->start_time, appointment_b->start_time);
}

// Function to print the appointment schedule
void print_schedule(Appointment schedule[], int num_appointments) {
    qsort(schedule, num_appointments, sizeof(Appointment), compare_appointments);

    printf("Schedule:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s: %s - %s\n", schedule[i].name, ctime(&schedule[i].start_time), ctime(&schedule[i].end_time));
    }
}

// Function to add an appointment to the schedule
void add_appointment(Appointment schedule[], int num_appointments, char name[], time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Cannot add more appointments. Schedule is full.\n");
        return;
    }

    strcpy(schedule[num_appointments].name, name);
    schedule[num_appointments].start_time = start_time;
    schedule[num_appointments].end_time = end_time;
    num_appointments++;
}

// Function to remove an appointment from the schedule
void remove_appointment(Appointment schedule[], int num_appointments, char name[]) {
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(schedule[i].name, name) == 0) {
            for (int j = i; j < num_appointments - 1; j++) {
                schedule[j] = schedule[j + 1];
            }
            num_appointments--;
            break;
        }
    }
}

int main() {
    Appointment schedule[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(schedule, num_appointments, "John", 1609459200, 1609462800);
    add_appointment(schedule, num_appointments, "Jane", 1609466400, 1609469600);

    print_schedule(schedule, num_appointments);

    remove_appointment(schedule, num_appointments, "John");

    print_schedule(schedule, num_appointments);

    return 0;
}