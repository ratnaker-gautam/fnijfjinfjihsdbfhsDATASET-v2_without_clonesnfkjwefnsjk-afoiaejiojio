//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct appointment {
    char name[50];
    char date[10];
    char time[10];
    char location[50];
    int duration;
} Appointment;

typedef struct appointment_list {
    Appointment appointments[100];
    int num_appointments;
} AppointmentList;

void print_appointment_list(AppointmentList* list) {
    printf("Appointment List:\n");
    for (int i = 0; i < list->num_appointments; i++) {
        printf("Name: %s\n", list->appointments[i].name);
        printf("Date: %s\n", list->appointments[i].date);
        printf("Time: %s\n", list->appointments[i].time);
        printf("Location: %s\n", list->appointments[i].location);
        printf("Duration: %d\n", list->appointments[i].duration);
        printf("\n");
    }
}

void add_appointment(AppointmentList* list, const char* name, const char* date, const char* time, const char* location, int duration) {
    Appointment new_appointment;
    strcpy(new_appointment.name, name);
    strcpy(new_appointment.date, date);
    strcpy(new_appointment.time, time);
    strcpy(new_appointment.location, location);
    new_appointment.duration = duration;
    list->appointments[list->num_appointments] = new_appointment;
    list->num_appointments++;
}

void remove_appointment(AppointmentList* list, int index) {
    list->num_appointments--;
    for (int i = index; i < list->num_appointments; i++) {
        list->appointments[i] = list->appointments[i + 1];
    }
}

int main() {
    AppointmentList list;
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int duration = rand() % 100;
        add_appointment(&list, "John Doe", "2022-05-05", "10:00", "Office 1", duration);
        add_appointment(&list, "Jane Smith", "2022-05-06", "15:30", "Conference Room", duration);
        add_appointment(&list, "Alice Johnson", "2022-05-07", "08:00", "Lab 3", duration);
    }

    print_appointment_list(&list);

    remove_appointment(&list, 1);

    print_appointment_list(&list);

    return 0;
}