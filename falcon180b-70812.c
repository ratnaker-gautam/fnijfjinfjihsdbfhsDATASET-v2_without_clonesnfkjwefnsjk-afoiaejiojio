//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_SLOTS 10

typedef struct {
    int day;
    int month;
    int year;
    int hour;
    int minute;
    char description[80];
} APPOINTMENT;

void print_appointment(APPOINTMENT appt) {
    printf("%02d/%02d/%04d %02d:%02d - %s\n", appt.day, appt.month, appt.year, appt.hour, appt.minute, appt.description);
}

int compare_appointments(const void* a, const void* b) {
    const APPOINTMENT* appt1 = a;
    const APPOINTMENT* appt2 = b;

    if(appt1->day < appt2->day) {
        return -1;
    } else if(appt1->day > appt2->day) {
        return 1;
    } else if(appt1->hour < appt2->hour) {
        return -1;
    } else if(appt1->hour > appt2->hour) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    APPOINTMENT appointments[MAX_DAYS][MAX_SLOTS];
    int num_appointments = 0;

    srand(time(NULL));

    for(int i = 0; i < MAX_DAYS; i++) {
        for(int j = 0; j < MAX_SLOTS; j++) {
            appointments[i][j].day = i + 1;
            appointments[i][j].month = 1;
            appointments[i][j].year = 2022;
            appointments[i][j].hour = rand() % 24;
            appointments[i][j].minute = rand() % 60;
            sprintf(appointments[i][j].description, "Appointment %d on day %d", j + 1, i + 1);
            num_appointments++;
        }
    }

    qsort(appointments[0], num_appointments, sizeof(APPOINTMENT), compare_appointments);

    printf("Appointments:\n");
    for(int i = 0; i < num_appointments; i++) {
        print_appointment(appointments[0][i]);
    }

    return 0;
}