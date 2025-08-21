//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// appointment structure
typedef struct {
    char name[50];
    int start_time;
    int end_time;
} appointment;

// function to compare start times of appointments
int compare_start_time(const void *a, const void *b) {
    const appointment *appointment_a = a;
    const appointment *appointment_b = b;

    if (appointment_a->start_time < appointment_b->start_time) {
        return -1;
    } else if (appointment_a->start_time > appointment_b->start_time) {
        return 1;
    } else {
        return 0;
    }
}

// function to print appointments
void print_appointments(appointment *appointments, int num_appointments) {
    printf("appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("name: %s\n", appointments[i].name);
        printf("start time: %d\n", appointments[i].start_time);
        printf("end time: %d\n\n", appointments[i].end_time);
    }
}

// function to schedule appointments
void schedule_appointments(appointment *appointments, int num_appointments) {
    qsort(appointments, num_appointments, sizeof(appointment), compare_start_time);
}

// main function
int main() {
    // initialize appointments
    appointment appointments[5] = {
        {"john", 1000, 1100},
        {"jane", 1200, 1300},
        {"bob", 1400, 1500},
        {"alice", 1600, 1700},
        {"david", 1800, 1900}
    };

    // schedule appointments
    schedule_appointments(appointments, 5);

    // print appointments
    print_appointments(appointments, 5);

    return 0;
}