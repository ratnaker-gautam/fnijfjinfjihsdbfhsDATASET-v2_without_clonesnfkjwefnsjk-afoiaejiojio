//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char title[50];
    int start;
    int end;
} Appointment;

Appointment schedule[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_appointment(const char* title, int start, int end) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Schedule is full! Can't add appointment: %s\n", title);
        return;
    }

    strcpy(schedule[num_appointments].title, title);
    schedule[num_appointments].start = start;
    schedule[num_appointments].end = end;
    num_appointments++;
}

void remove_appointment(const char* title) {
    int i;

    for (i = 0; i < num_appointments; i++) {
        if (strcmp(schedule[i].title, title) == 0) {
            for (int j = i; j < num_appointments - 1; j++) {
                schedule[j] = schedule[j + 1];
            }
            num_appointments--;
            printf("Appointment %s removed successfully!\n", title);
            return;
        }
    }

    printf("Appointment %s not found in the schedule!\n", title);
}

void print_schedule() {
    int i;

    printf("\n=== Schedule ===\n");
    for (i = 0; i < num_appointments; i++) {
        printf("%s: %d:%02d - %d:%02d\n", schedule[i].title, schedule[i].start / 60, schedule[i].start % 60, schedule[i].end / 60, schedule[i].end % 60);
    }
}

int main() {
    add_appointment("Team Meeting", 9, 10);
    add_appointment("Interview", 11, 13);
    add_appointment("Doctor's Appointment", 15, 16);
    add_appointment("Lunch Break", 12, 13);
    add_appointment("Coding Session", 14, 18);

    print_schedule();

    remove_appointment("Lunch Break");

    print_schedule();

    return 0;
}