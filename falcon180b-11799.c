//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    int date;
    int month;
    int year;
    int hour;
    int minute;
} Appointment;

void addAppointment(Appointment appointments[], int size, char* name, int date, int month, int year, int hour, int minute) {
    if (size >= MAX_APPOINTMENTS) {
        printf("Sorry, the schedule is full.\n");
        return;
    }

    strcpy(appointments[size].name, name);
    appointments[size].date = date;
    appointments[size].month = month;
    appointments[size].year = year;
    appointments[size].hour = hour;
    appointments[size].minute = minute;

    printf("Appointment added for %s on %d/%d/%d at %d:%d.\n", name, date, month, year, hour, minute);
    size++;
}

void displaySchedule(Appointment appointments[], int size) {
    printf("Schedule:\n");
    for (int i = 0; i < size; i++) {
        printf("%s on %d/%d/%d at %d:%d\n", appointments[i].name, appointments[i].date, appointments[i].month, appointments[i].year, appointments[i].hour, appointments[i].minute);
    }
}

void removeAppointment(Appointment appointments[], int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(appointments[i].name, name) == 0) {
            printf("Appointment removed for %s.\n", name);
            for (int j = i; j < size - 1; j++) {
                strcpy(appointments[j].name, appointments[j+1].name);
                appointments[j].date = appointments[j+1].date;
                appointments[j].month = appointments[j+1].month;
                appointments[j].year = appointments[j+1].year;
                appointments[j].hour = appointments[j+1].hour;
                appointments[j].minute = appointments[j+1].minute;
            }
            size--;
            return;
        }
    }

    printf("Sorry, no appointment found for %s.\n", name);
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int size = 0;

    addAppointment(appointments, size, "Dentist", 1, 1, 2022, 10, 0);
    addAppointment(appointments, size, "Meeting", 2, 1, 2022, 14, 30);
    addAppointment(appointments, size, "Birthday Party", 5, 2, 2022, 18, 0);

    displaySchedule(appointments, size);

    removeAppointment(appointments, size, "Meeting");

    displaySchedule(appointments, size);

    return 0;
}