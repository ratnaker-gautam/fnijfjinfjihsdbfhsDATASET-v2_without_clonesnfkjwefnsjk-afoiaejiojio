//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 100

struct Appointment {
    char name[MAX_LENGTH];
    char time[MAX_LENGTH];
    int duration;
};

struct Calendar {
    struct Appointment appointments[MAX_LENGTH];
    int size;
    int current_appointment;
};

void add_appointment(struct Calendar *calendar, char *name, char *time, int duration) {
    if (calendar->size == MAX_LENGTH) {
        fprintf(stderr, "Calendar is full\n");
        return;
    }

    if (strlen(name) > MAX_LENGTH) {
        fprintf(stderr, "Name too long\n");
        return;
    }

    if (strlen(time) > MAX_LENGTH) {
        fprintf(stderr, "Time too long\n");
        return;
    }

    struct Appointment new_appointment;
    strcpy(new_appointment.name, name);
    strcpy(new_appointment.time, time);
    new_appointment.duration = duration;

    calendar->appointments[calendar->size] = new_appointment;
    calendar->size++;

    printf("Appointment added\n");
}

void delete_appointment(struct Calendar *calendar, char *name) {
    for (int i = 0; i < calendar->size; i++) {
        if (strcmp(calendar->appointments[i].name, name) == 0) {
            strcpy(calendar->appointments[i].name, "");
            strcpy(calendar->appointments[i].time, "");
            calendar->appointments[i].duration = 0;
            calendar->size--;
            printf("Appointment deleted\n");
            break;
        }
    }
}

void show_appointments(struct Calendar *calendar) {
    for (int i = 0; i < calendar->size; i++) {
        printf("Name: %s, Time: %s, Duration: %d\n", calendar->appointments[i].name, calendar->appointments[i].time, calendar->appointments[i].duration);
    }
}

int main() {
    struct Calendar calendar;
    calendar.size = 0;
    calendar.current_appointment = -1;

    add_appointment(&calendar, "John Doe", "10:00 AM", 60);
    add_appointment(&calendar, "Jane Doe", "2:00 PM", 120);

    show_appointments(&calendar);

    delete_appointment(&calendar, "John Doe");

    show_appointments(&calendar);

    return 0;
}