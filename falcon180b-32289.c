//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct appointment_t {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int start_time;
    int end_time;
} Appointment;

typedef struct {
    int num_appointments;
    Appointment appointments[MAX_APPOINTMENTS];
} Schedule;

void schedule_init(Schedule *schedule) {
    schedule->num_appointments = 0;
}

void schedule_add_appointment(Schedule *schedule, const char *name, const char *description, int start_time, int end_time) {
    if (schedule->num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Schedule is full.\n");
        return;
    }

    strncpy(schedule->appointments[schedule->num_appointments].name, name, MAX_NAME_LENGTH);
    strncpy(schedule->appointments[schedule->num_appointments].description, description, MAX_DESCRIPTION_LENGTH);
    schedule->appointments[schedule->num_appointments].start_time = start_time;
    schedule->appointments[schedule->num_appointments].end_time = end_time;

    schedule->num_appointments++;
}

void schedule_print(Schedule *schedule) {
    printf("Schedule:\n");
    for (int i = 0; i < schedule->num_appointments; i++) {
        printf("Name: %s\n", schedule->appointments[i].name);
        printf("Description: %s\n", schedule->appointments[i].description);
        printf("Start time: %d\n", schedule->appointments[i].start_time);
        printf("End time: %d\n", schedule->appointments[i].end_time);
        printf("\n");
    }
}

int main() {
    Schedule schedule;
    schedule_init(&schedule);

    schedule_add_appointment(&schedule, "Meeting with boss", "Discuss project status", 1000, 1100);
    schedule_add_appointment(&schedule, "Lunch with colleagues", "Grab some food", 1200, 1300);
    schedule_add_appointment(&schedule, "Client call", "Discuss project details", 1400, 1500);

    schedule_print(&schedule);

    return 0;
}