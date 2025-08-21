//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

struct appointment {
    char name[50];
    char description[100];
    int day;
    int month;
    int year;
    int hour;
    int minute;
};

struct appointment_list {
    struct appointment appointments[MAX_APPOINTMENTS];
    int num_appointments;
};

void add_appointment(struct appointment_list *list, struct appointment *appt) {
    if (list->num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Appointment list is full.\n");
        return;
    }

    list->appointments[list->num_appointments++] = *appt;
}

void print_appointment(struct appointment *appt) {
    printf("%s\n", appt->name);
    printf("%s\n", appt->description);
    printf("%d/%d/%d\n", appt->day, appt->month, appt->year);
    printf("%d:%d\n", appt->hour, appt->minute);
}

void print_appointment_list(struct appointment_list *list) {
    for (int i = 0; i < list->num_appointments; i++) {
        print_appointment(&list->appointments[i]);
        printf("\n");
    }
}

int main() {
    struct appointment_list list;

    list.num_appointments = 0;

    struct appointment appt1;
    strcpy(appt1.name, "Doctor's appointment");
    strcpy(appt1.description, "Annual checkup");
    appt1.day = 15;
    appt1.month = 3;
    appt1.year = 2023;
    appt1.hour = 10;
    appt1.minute = 30;

    add_appointment(&list, &appt1);

    struct appointment appt2;
    strcpy(appt2.name, "Lunch with friends");
    strcpy(appt2.description, "Catching up");
    appt2.day = 22;
    appt2.month = 4;
    appt2.year = 2023;
    appt2.hour = 12;
    appt2.minute = 0;

    add_appointment(&list, &appt2);

    print_appointment_list(&list);

    return 0;
}