//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 1000
#define MAX_LENGTH 100

typedef struct {
    char description[MAX_LENGTH];
    time_t start_time;
    time_t end_time;
} Appointment;

void add_appointment(Appointment *appointments, int num_appointments, char *description, time_t start_time, time_t end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: maximum number of appointments reached.\n");
        return;
    }
    strncpy(appointments[num_appointments].description, description, MAX_LENGTH);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;
    num_appointments++;
}

void print_appointments(Appointment *appointments, int num_appointments) {
    for (int i = 0; i < num_appointments; i++) {
        printf("%s: %s - %s\n", appointments[i].description, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
    }
}

void schedule_appointment(Appointment *appointments, int num_appointments, char *description, time_t start_time, time_t end_time) {
    for (int i = 0; i < num_appointments; i++) {
        if ((appointments[i].start_time >= start_time && appointments[i].start_time <= end_time) ||
            (appointments[i].end_time >= start_time && appointments[i].end_time <= end_time)) {
            printf("Error: appointment conflicts with existing appointment.\n");
            return;
        }
    }
    add_appointment(appointments, num_appointments, description, start_time, end_time);
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Meeting with boss", (time_t)1514764800, (time_t)1514769600);
    add_appointment(appointments, num_appointments, "Lunch with client", (time_t)1514773600, (time_t)1514777200);

    print_appointments(appointments, num_appointments);

    schedule_appointment(appointments, num_appointments, "Doctor's appointment", (time_t)1514780800, (time_t)1514784400);

    print_appointments(appointments, num_appointments);

    return 0;
}