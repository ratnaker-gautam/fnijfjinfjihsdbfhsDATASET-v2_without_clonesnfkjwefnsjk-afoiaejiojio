//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct appointment {
    int startTime;
    int duration;
    int priority;
};

void printAppointments(struct appointment *appointments, int numAppointments) {
    for (int i = 0; i < numAppointments; i++) {
        printf("Appointment %d starts at %d and lasts %d minutes with a priority of %d.\n", i + 1, appointments[i].startTime, appointments[i].duration, appointments[i].priority);
    }
}

int main() {
    struct appointment appointments[5];

    // Add appointments
    appointments[0].startTime = 9;
    appointments[0].duration = 1;
    appointments[0].priority = 2;

    appointments[1].startTime = 11;
    appointments[1].duration = 2;
    appointments[1].priority = 3;

    appointments[2].startTime = 14;
    appointments[2].duration = 1;
    appointments[2].priority = 1;

    appointments[3].startTime = 15;
    appointments[3].duration = 2;
    appointments[3].priority = 2;

    appointments[4].startTime = 16;
    appointments[4].duration = 1;
    appointments[4].priority = 3;

    // Sort appointments by priority
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (appointments[i].priority > appointments[j].priority) {
                struct appointment temp = appointments[i];
                appointments[i] = appointments[j];
                appointments[j] = temp;
            }
        }
    }

    // Print appointments
    printAppointments(appointments, 5);

    return 0;
}