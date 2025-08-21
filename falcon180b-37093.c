//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    time_t start_time;
    time_t end_time;
    char description[100];
} appointment;

void add_appointment(appointment* list, int num_appointments, char* name, time_t start_time, time_t end_time, char* description) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }

    strcpy(list[num_appointments].name, name);
    list[num_appointments].start_time = start_time;
    list[num_appointments].end_time = end_time;
    strcpy(list[num_appointments].description, description);

    num_appointments++;
}

void display_appointments(appointment* list, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s - %s\n", list[i].name, ctime(&list[i].start_time), list[i].description);
    }
}

void search_appointment(appointment* list, int num_appointments, char* name) {
    for (int i = 0; i < num_appointments; i++) {
        if (strcmp(list[i].name, name) == 0) {
            printf("Found appointment for %s:\n", name);
            printf("%s - %s - %s\n", list[i].name, ctime(&list[i].start_time), list[i].description);
            return;
        }
    }

    printf("No appointment found for %s.\n", name);
}

int main() {
    appointment list[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(list, num_appointments, "John Doe", 1638464800, 1638468400, "Meeting with Jane Smith");
    add_appointment(list, num_appointments, "Jane Smith", 1638466000, 1638469000, "Lunch with John Doe");

    display_appointments(list, num_appointments);

    search_appointment(list, num_appointments, "John Doe");
    search_appointment(list, num_appointments, "Jane Smith");

    return 0;
}