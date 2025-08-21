//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_NAME_LENGTH 50
#define MAX_APPOINTMENT_TIME_LENGTH 10

typedef struct {
    char name[MAX_APPOINTMENT_NAME_LENGTH];
    char start_time[MAX_APPOINTMENT_TIME_LENGTH];
    char end_time[MAX_APPOINTMENT_TIME_LENGTH];
} Appointment;

typedef struct {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments;
} Calendar;

void print_calendar(Calendar calendar);
void add_appointment(Calendar *calendar, char name[], char start_time[], char end_time[]);
void remove_appointment(Calendar *calendar, int index);

int main() {
    Calendar my_calendar = {0};

    add_appointment(&my_calendar, "Doctor", "10:30", "11:30");
    add_appointment(&my_calendar, "Dentist", "14:00", "15:00");
    add_appointment(&my_calendar, "Lunch", "12:30", "13:30");

    printf("My calendar:\n");
    print_calendar(my_calendar);

    remove_appointment(&my_calendar, 1);

    printf("\nMy updated calendar:\n");
    print_calendar(my_calendar);

    return 0;
}

void print_calendar(Calendar calendar) {
    int i;

    printf("\n%s\n", "===========");
    printf("%s\n", "| MONDAY   |");
    printf("%s\n", "===========");

    for (i = 0; i < calendar.num_appointments; i++) {
        if (strcmp(calendar.appointments[i].start_time, "00:00") != 0) {
            printf("%s %s - %s %s | %s\n", calendar.appointments[i].start_time,
                calendar.appointments[i].name,
                calendar.appointments[i].end_time,
                (strcmp(calendar.appointments[i].end_time, "00:00") != 0 ? calendar.appointments[i].end_time : ""),
                calendar.appointments[i].name);
        }
    }

    printf("%s\n", "===========");
}

void add_appointment(Calendar *calendar, char name[], char start_time[], char end_time[]) {
    if (calendar->num_appointments < MAX_APPOINTMENTS) {
        strcpy(calendar->appointments[calendar->num_appointments].name, name);
        strcpy(calendar->appointments[calendar->num_appointments].start_time, start_time);
        strcpy(calendar->appointments[calendar->num_appointments].end_time, end_time);
        calendar->num_appointments++;
    } else {
        printf("Error: Maximum number of appointments reached.\n");
    }
}

void remove_appointment(Calendar *calendar, int index) {
    if (index >= 0 && index < calendar->num_appointments) {
        memmove(&calendar->appointments[index], &calendar->appointments[index + 1],
            (calendar->num_appointments - index - 1) * sizeof(Appointment));
        calendar->num_appointments--;
    } else {
        printf("Error: Invalid index.\n");
    }
}