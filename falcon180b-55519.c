//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

struct appointment {
    char name[50];
    int year, month, day, hour, minute;
};

void add_appointment(struct appointment* appointments, int num_appointments, char* name, int year, int month, int day, int hour, int minute) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Oh, woe is me! My schedule is full to the brim with appointments.\n");
        return;
    }

    struct appointment new_appointment = {
       .name = name,
       .year = year,
       .month = month,
       .day = day,
       .hour = hour,
       .minute = minute
    };

    appointments[num_appointments] = new_appointment;
    num_appointments++;
}

void display_appointments(struct appointment* appointments, int num_appointments) {
    printf("Pray, let me see what appointments lie ahead:\n");
    for (int i = 0; i < num_appointments; i++) {
        struct tm appointment_time = {
           .tm_year = appointments[i].year - 1900,
           .tm_mon = appointments[i].month - 1,
           .tm_mday = appointments[i].day,
           .tm_hour = appointments[i].hour,
           .tm_min = appointments[i].minute,
           .tm_sec = 0,
           .tm_isdst = -1
        };

        char appointment_string[80];
        strftime(appointment_string, sizeof(appointment_string), "%a %b %d %H:%M", &appointment_time);

        printf("%s - %s\n", appointments[i].name, appointment_string);
    }
}

int main() {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    add_appointment(appointments, num_appointments, "Juliet Capulet", 1595, 7, 14, 18, 0);
    add_appointment(appointments, num_appointments, "Romeo Montague", 1595, 7, 15, 6, 0);

    display_appointments(appointments, num_appointments);

    return 0;
}