//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_TIME_SLOTS 10

typedef struct {
    int id;
    char name[50];
    int start_time;
    int end_time;
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_appointment(int id, char* name, int start_time, int end_time) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_appointments; i++) {
        if (appointments[i].id == id) {
            printf("Error: Appointment with ID %d already exists.\n", id);
            return;
        }
    }

    strcpy(appointments[num_appointments].name, name);
    appointments[num_appointments].id = id;
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;

    num_appointments++;
}

void print_appointments() {
    if (num_appointments == 0) {
        printf("No appointments found.\n");
        return;
    }

    printf("Appointments:\n");
    printf("ID\tName\tStart Time\tEnd Time\n");

    int i;
    for (i = 0; i < num_appointments; i++) {
        printf("%d\t%s\t%d\t%d\n", appointments[i].id, appointments[i].name, appointments[i].start_time, appointments[i].end_time);
    }
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_APPOINTMENTS; i++) {
        int id = rand() % 10000;
        char name[50];
        sprintf(name, "Appointment %d", id);
        int start_time = rand() % (24 * 60);
        int end_time = start_time + rand() % (60 * 6);
        add_appointment(id, name, start_time, end_time);
    }

    print_appointments();

    return 0;
}