//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50

struct appointment {
    char name[MAX_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
};

void add_appointment(struct appointment *appointments, int num_appointments, char *name, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Too many appointments\n");
        return;
    }

    strncpy(appointments[num_appointments].name, name, MAX_NAME_LENGTH);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;

    num_appointments++;
}

void print_appointments(struct appointment *appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s: %s - %s\n", appointments[i].name, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
    }
}

void schedule_appointment(struct appointment *appointments, int num_appointments, char *name, time_t start_time, time_t end_time) {
    for (int i = 0; i < num_appointments; i++) {
        if (appointments[i].start_time == start_time && appointments[i].end_time == end_time) {
            printf("Error: Appointment already scheduled\n");
            return;
        }
    }

    add_appointment(appointments, num_appointments, name, start_time, end_time);
}

int main() {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Meeting with Boss", 1620000000, 1620000100);
    add_appointment(appointments, num_appointments, "Lunch with Friends", 1620006000, 1620009000);

    print_appointments(appointments, num_appointments);

    return 0;
}