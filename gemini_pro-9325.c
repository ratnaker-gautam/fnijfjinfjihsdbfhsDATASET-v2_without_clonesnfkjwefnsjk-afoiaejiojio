//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of an appointment
typedef struct appointment {
    char *name;
    char *description;
    int start_time;
    int end_time;
} appointment;

// Define the structure of a day's appointments
typedef struct day {
    appointment *appointments[10];
    int num_appointments;
} day;

// Define the structure of a week's appointments
typedef struct week {
    day days[7];
} week;

// Create a new appointment
appointment *create_appointment(char *name, char *description, int start_time, int end_time) {
    appointment *new_appointment = malloc(sizeof(appointment));
    new_appointment->name = strdup(name);
    new_appointment->description = strdup(description);
    new_appointment->start_time = start_time;
    new_appointment->end_time = end_time;
    return new_appointment;
}

// Add an appointment to a day
void add_appointment(day *day, appointment *appointment) {
    if (day->num_appointments < 10) {
        day->appointments[day->num_appointments] = appointment;
        day->num_appointments++;
    } else {
        printf("Error: Day is full.\n");
    }
}

// Print the appointments for a day
void print_day(day *day) {
    for (int i = 0; i < day->num_appointments; i++) {
        printf("%s, %s, %d, %d\n", day->appointments[i]->name, day->appointments[i]->description, day->appointments[i]->start_time, day->appointments[i]->end_time);
    }
}

// Print the appointments for a week
void print_week(week *week) {
    for (int i = 0; i < 7; i++) {
        printf("Day %d:\n", i + 1);
        print_day(&week->days[i]);
    }
}

// Get the user's input
void get_input(char *input, int size) {
    fgets(input, size, stdin);
    input[strlen(input) - 1] = '\0'; // Remove the newline character
}

// Main function
int main() {
    // Create a new week
    week week;
    for (int i = 0; i < 7; i++) {
        week.days[i].num_appointments = 0;
    }

    // Get the user's input
    char input[100];
    printf("Enter a command (add, print, quit): ");
    get_input(input, 100);

    // Process the user's input
    while (strcmp(input, "quit") != 0) {
        if (strcmp(input, "add") == 0) {
            // Add an appointment
            char name[100];
            char description[100];
            int start_time;
            int end_time;
            printf("Enter the appointment name: ");
            get_input(name, 100);
            printf("Enter the appointment description: ");
            get_input(description, 100);
            printf("Enter the appointment start time (hh:mm): ");
            scanf("%d:%d", &start_time, &end_time);
            appointment *new_appointment = create_appointment(name, description, start_time, end_time);
            printf("Enter the day of the week (1-7): ");
            int day_of_week;
            scanf("%d", &day_of_week);
            add_appointment(&week.days[day_of_week - 1], new_appointment);
        } else if (strcmp(input, "print") == 0) {
            // Print the appointments
            print_week(&week);
        } else {
            printf("Invalid command.\n");
        }

        // Get the user's input
        printf("Enter a command (add, print, quit): ");
        get_input(input, 100);
    }

    return 0;
}