//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

struct appointment {
    char name[50];
    int year, month, day, hour, minute;
};

void add_appointment(struct appointment* appointments, int size, struct appointment new_appointment) {
    if (size >= MAX_APPOINTMENTS) {
        printf("Error: Cannot add more appointments.\n");
        return;
    }

    int i;
    for (i = 0; i < size; i++) {
        if (appointments[i].year == new_appointment.year &&
            appointments[i].month == new_appointment.month &&
            appointments[i].day == new_appointment.day &&
            appointments[i].hour == new_appointment.hour &&
            appointments[i].minute == new_appointment.minute) {
            printf("Error: Appointment already exists.\n");
            return;
        }
    }

    appointments[size] = new_appointment;
    size++;
}

void remove_appointment(struct appointment* appointments, int size, int index) {
    if (index >= size) {
        printf("Error: Appointment not found.\n");
        return;
    }

    size--;

    int i;
    for (i = index; i < size; i++) {
        appointments[i] = appointments[i + 1];
    }
}

void print_appointments(struct appointment* appointments, int size) {
    printf("Appointments:\n");

    int i;
    for (i = 0; i < size; i++) {
        printf("%s - %04d-%02d-%02d %02d:%02d\n", appointments[i].name, appointments[i].year, appointments[i].month, appointments[i].day, appointments[i].hour, appointments[i].minute);
    }
}

int main() {
    struct appointment appointments[MAX_APPOINTMENTS];
    int size = 0;

    add_appointment(appointments, size, (struct appointment) {"John Doe", 2021, 11, 15, 10, 0});
    add_appointment(appointments, size, (struct appointment) {"Jane Smith", 2021, 11, 15, 11, 30});
    add_appointment(appointments, size, (struct appointment) {"Bob Johnson", 2021, 11, 16, 14, 0});

    print_appointments(appointments, size);

    remove_appointment(appointments, size, 1);

    print_appointments(appointments, size);

    return 0;
}