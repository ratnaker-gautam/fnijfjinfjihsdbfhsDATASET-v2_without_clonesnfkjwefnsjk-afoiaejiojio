//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char location[50];
    char start_time[20];
    char end_time[20];
    int duration;
    int priority;
} Appointment;

typedef struct {
    Appointment *appointments;
    int num_appointments;
} Calendar;

void add_appointment(Calendar *calendar, const char *name, const char *email, const char *phone, const char *location, const char *start_time, const char *end_time, int duration, int priority) {
    Appointment new_appointment;
    strcpy(new_appointment.name, name);
    strcpy(new_appointment.email, email);
    strcpy(new_appointment.phone, phone);
    strcpy(new_appointment.location, location);
    strcpy(new_appointment.start_time, start_time);
    strcpy(new_appointment.end_time, end_time);
    new_appointment.duration = duration;
    new_appointment.priority = priority;
    
    calendar->num_appointments++;
    if (calendar->num_appointments == 1) {
        calendar->appointments = &new_appointment;
    } else {
        Appointment *new_ptr = (Appointment*)malloc(sizeof(Appointment));
        *new_ptr = new_appointment;
        calendar->appointments = new_ptr;
    }
}

void print_calendar(Calendar *calendar) {
    printf("Calendar: %d appointments\n", calendar->num_appointments);
    for (int i = 0; i < calendar->num_appointments; i++) {
        printf("Appointment %d:\n", i+1);
        printf("Name: %s\n", calendar->appointments[i].name);
        printf("Email: %s\n", calendar->appointments[i].email);
        printf("Phone: %s\n", calendar->appointments[i].phone);
        printf("Location: %s\n", calendar->appointments[i].location);
        printf("Start Time: %s\n", calendar->appointments[i].start_time);
        printf("End Time: %s\n", calendar->appointments[i].end_time);
        printf("Duration: %d\n", calendar->appointments[i].duration);
        printf("Priority: %d\n\n", calendar->appointments[i].priority);
    }
}

int main() {
    Calendar calendar;
    calendar.num_appointments = 0;
    calendar.appointments = NULL;
    
    add_appointment(&calendar, "John Smith", "john.smith@example.com", "555-1234", "123 Main St", "10:00 AM", "11:00 AM", 60, 2);
    add_appointment(&calendar, "Jane Doe", "jane.doe@example.com", "555-5678", "456 Elm St", "2:00 PM", "3:00 PM", 60, 3);
    add_appointment(&calendar, "Bob Johnson", "bob.johnson@example.com", "555-9876", "789 Oak St", "9:00 AM", "10:00 AM", 30, 1);
    
    print_calendar(&calendar);
    
    return 0;
}