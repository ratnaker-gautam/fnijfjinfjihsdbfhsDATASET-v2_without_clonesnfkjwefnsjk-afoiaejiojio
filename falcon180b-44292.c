//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_LENGTH 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
    char description[MAX_APPOINTMENT_LENGTH];
} appointment;

void add_appointment(appointment* appointments, int num_appointments, char* name, time_t start_time, time_t end_time, char* description) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more than %d appointments.\n", MAX_APPOINTMENTS);
        return;
    }

    strcpy(appointments[num_appointments].name, name);
    appointments[num_appointments].start_time = start_time;
    appointments[num_appointments].end_time = end_time;
    strcpy(appointments[num_appointments].description, description);

    num_appointments++;
}

void print_appointments(appointment* appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s to %s - %s\n", appointments[i].name, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time), appointments[i].description);
    }
}

void sort_appointments(appointment* appointments, int num_appointments) {
    for (int i = 0; i < num_appointments - 1; i++) {
        for (int j = i + 1; j < num_appointments; j++) {
            if (appointments[i].start_time > appointments[j].start_time) {
                appointment temp = appointments[i];
                appointments[i] = appointments[j];
                appointments[j] = temp;
            }
        }
    }
}

int main() {
    appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "John Doe", 1609459200, 1609462800, "Meeting with Jane Smith");
    add_appointment(appointments, num_appointments, "Jane Smith", 1609466400, 1609469600, "Lunch with John Doe");
    add_appointment(appointments, num_appointments, "John Doe", 1609476000, 1609480800, "Doctor's appointment");

    sort_appointments(appointments, num_appointments);
    print_appointments(appointments, num_appointments);

    return 0;
}