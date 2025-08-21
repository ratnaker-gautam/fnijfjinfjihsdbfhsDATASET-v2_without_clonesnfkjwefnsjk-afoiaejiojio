//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPT 100
#define MAX_NAME 50
#define MAX_DURATION 10

// Define a struct for appointment
typedef struct {
    char name[MAX_NAME];
    int start, end;
} appt;

// Define a global variable for appointments array
appt appointments[MAX_APPT];
int num_appts = 0;

// Function to add an appointment
void add_appt(char *name, int start, int duration) {
    if (num_appts >= MAX_APPT) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }

    // Calculate end time
    appointments[num_appts].start = start;
    appointments[num_appts].end = start + duration;

    // Copy name
    strcpy(appointments[num_appts].name, name);

    num_appts++;
}

// Function to print all appointments
void print_appts() {
    int i;

    printf("\nAppointment Schedule:\n");
    for (i = 0; i < num_appts; i++) {
        printf("%s (%d-%d): %s\n", appointments[i].name, appointments[i].start, appointments[i].end, appointments[i].name);
    }
}

// Function to check if there is any conflict in adding an appointment
int is_conflicting(int start, int duration) {
    int i;

    for (i = 0; i < num_appts; i++) {
        if ((appointments[i].start <= start && start <= appointments[i].end) ||
            (appointments[i].start < start && start + duration > appointments[i].end) ||
            (appointments[i].end < start && start + duration > appointments[i].end)) {
            return 1;
        }
    }

    return 0;
}

// Function to get current time and return it as a Unix timestamp
long current_time() {
    time_t rawtime;
    struct tm *timeinfo;
    char time_string[80];
    long unix_time;

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(time_string, sizeof(time_string), "%Y%m%d%H%M%S", timeinfo);
    unix_time = strtol(time_string, NULL, 10);

    return unix_time;
}

// Main function
int main() {
    char name[MAX_NAME];
    int start, duration;
    long current;

    // Add some initial appointments
    add_appt("Doctor", 9 * 60, 60);
    add_appt("Dentist", 14 * 60, 30);
    add_appt("Lunch", 12 * 60, 60);

    while (1) {
        printf("\nWelcome to the Irregular Appointment Scheduler! (Enter 'q' to quit)\n");
        printf("Current time: %ld\n", current_time());

        printf("Enter appointment name: ");
        scanf("%s", name);

        if (strcmp(name, "q") == 0) {
            break;
        }

        printf("Enter appointment start time (in minutes): ");
        scanf("%d", &start);

        printf("Enter appointment duration (in minutes): ");
        scanf("%d", &duration);

        if (is_conflicting(start, duration)) {
            printf("Error: Conflicting appointment.\n");
            continue;
        }

        add_appt(name, start, duration);
    }

    print_appts();

    return 0;
}