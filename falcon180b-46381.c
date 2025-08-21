//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: statistical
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
        printf("Error: cannot add more appointments.\n");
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
        printf("%s - %s to %s\n", appointments[i].name, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
    }
}

int main() {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[MAX_NAME_LENGTH];
        strncpy(name, "Appointment ", MAX_NAME_LENGTH);
        name[strlen(name) - 1] = '0' + i;
        time_t start_time = rand() % 24 * 60 * 60 + time(NULL);
        time_t end_time = start_time + 60 * 60;

        add_appointment(appointments, num_appointments, name, start_time, end_time);
    }

    print_appointments(appointments, num_appointments);

    return 0;
}