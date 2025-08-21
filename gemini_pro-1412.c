//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

struct appointment {
    char name[50];
    char date[20];
    char time[20];
};

struct appointment_scheduler {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments;
};

void init_appointment_scheduler(struct appointment_scheduler *scheduler) {
    scheduler->num_appointments = 0;
}

void add_appointment(struct appointment_scheduler *scheduler, struct appointment *appointment) {
    if (scheduler->num_appointments < MAX_APPOINTMENTS) {
        scheduler->appointments[scheduler->num_appointments++] = *appointment;
    } else {
        printf("Appointment scheduler is full.\n");
    }
}

void remove_appointment(struct appointment_scheduler *scheduler, char *name) {
    int i;
    for (i = 0; i < scheduler->num_appointments; i++) {
        if (strcmp(scheduler->appointments[i].name, name) == 0) {
            scheduler->appointments[i] = scheduler->appointments[scheduler->num_appointments - 1];
            scheduler->num_appointments--;
            return;
        }
    }
    printf("Appointment not found.\n");
}

void print_appointment_scheduler(struct appointment_scheduler *scheduler) {
    int i;
    for (i = 0; i < scheduler->num_appointments; i++) {
        printf("%s %s %s\n", scheduler->appointments[i].name, scheduler->appointments[i].date, scheduler->appointments[i].time);
    }
}

int main() {
    struct appointment_scheduler scheduler;
    struct appointment appointment;

    init_appointment_scheduler(&scheduler);

    strcpy(appointment.name, "John Smith");
    strcpy(appointment.date, "2023-03-08");
    strcpy(appointment.time, "10:00 AM");
    add_appointment(&scheduler, &appointment);

    strcpy(appointment.name, "Jane Doe");
    strcpy(appointment.date, "2023-03-09");
    strcpy(appointment.time, "11:00 AM");
    add_appointment(&scheduler, &appointment);

    print_appointment_scheduler(&scheduler);

    remove_appointment(&scheduler, "Jane Doe");

    print_appointment_scheduler(&scheduler);

    return 0;
}