//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Appointment {
    int id;
    char *description;
    time_t start_time;
    time_t end_time;
} Appointment;

Appointment *new_appointment(int id, char *description, time_t start_time, time_t end_time) {
    Appointment *appointment = malloc(sizeof(Appointment));
    appointment->id = id;
    appointment->description = description;
    appointment->start_time = start_time;
    appointment->end_time = end_time;
    return appointment;
}

void delete_appointment(Appointment *appointment) {
    free(appointment->description);
    free(appointment);
}

typedef struct AppointmentList {
    Appointment **appointments;
    int size;
} AppointmentList;

AppointmentList *new_appointment_list() {
    AppointmentList *list = malloc(sizeof(AppointmentList));
    list->appointments = malloc(sizeof(Appointment *) * 10);
    list->size = 0;
    return list;
}

void delete_appointment_list(AppointmentList *list) {
    for (int i = 0; i < list->size; i++) {
        delete_appointment(list->appointments[i]);
    }
    free(list->appointments);
    free(list);
}

typedef struct Calendar {
    AppointmentList *appointments;
} Calendar;

Calendar *new_calendar() {
    Calendar *calendar = malloc(sizeof(Calendar));
    calendar->appointments = new_appointment_list();
    return calendar;
}

void delete_calendar(Calendar *calendar) {
    delete_appointment_list(calendar->appointments);
    free(calendar);
}

void add_appointment(Calendar *calendar, Appointment *appointment) {
    calendar->appointments->appointments[calendar->appointments->size++] = appointment;
}

void print_appointments(Calendar *calendar) {
    for (int i = 0; i < calendar->appointments->size; i++) {
        Appointment *appointment = calendar->appointments->appointments[i];
        printf("Appointment ID: %d\n", appointment->id);
        printf("Description: %s\n", appointment->description);
        printf("Start time: %s\n", ctime(&appointment->start_time));
        printf("End time: %s\n", ctime(&appointment->end_time));
        printf("\n");
    }
}

int main() {
    Calendar *calendar = new_calendar();

    Appointment *appointment1 = new_appointment(1, "Meeting with the boss", time(NULL) + 3600, time(NULL) + 4200);
    Appointment *appointment2 = new_appointment(2, "Lunch with a friend", time(NULL) + 7200, time(NULL) + 8400);
    Appointment *appointment3 = new_appointment(3, "Go to the gym", time(NULL) + 10800, time(NULL) + 12000);

    add_appointment(calendar, appointment1);
    add_appointment(calendar, appointment2);
    add_appointment(calendar, appointment3);

    print_appointments(calendar);

    delete_calendar(calendar);

    return 0;
}