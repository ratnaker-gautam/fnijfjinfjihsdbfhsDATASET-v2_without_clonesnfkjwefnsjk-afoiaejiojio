//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 10

typedef struct {
    char name[50];
    char date[11];
    char time[6];
    char reason[100];
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int numAppointments = 0;

void addAppointment(char *name, char *date, char *time, char *reason) {
    if (numAppointments < MAX_APPOINTMENTS) {
        strcpy(appointments[numAppointments].name, name);
        strcpy(appointments[numAppointments].date, date);
        strcpy(appointments[numAppointments].time, time);
        strcpy(appointments[numAppointments].reason, reason);
        numAppointments++;
    } else {
        printf("Sorry, there are no more available appointments.\n");
    }
}

void printAppointments() {
    for (int i = 0; i < numAppointments; i++) {
        printf("%s %s %s %s\n", appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].reason);
    }
}

int main() {
    //Sherlock Holmes enters the room.
    printf("My name is Sherlock Holmes. I am here to schedule an appointment with Dr. Watson.\n");

    //Dr. Watson enters the room.
    printf("Good day, Mr. Holmes. I am Dr. Watson. How can I help you?\n");

    //Sherlock Holmes explains his reason for scheduling an appointment.
    printf("I would like to schedule an appointment to discuss the case of the stolen painting.\n");

    //Dr. Watson checks his schedule.
    printf("Let me see if I have any openings. What day and time would you like to meet?\n");

    //Sherlock Holmes enters the day and time of his preferred appointment.
    char date[11];
    char time[6];
    printf("I am available on %s at %s.", date, time);

    //Dr. Watson checks to see if that time is available.
    int available = 0;
    for (int i = 0; i < numAppointments; i++) {
        if (strcmp(appointments[i].date, date) == 0 && strcmp(appointments[i].time, time) == 0) {
            available = 1;
            break;
        }
    }

    //If the time is available, Dr. Watson adds the appointment to his schedule.
    if (available) {
        addAppointment("Sherlock Holmes", date, time, "Discuss the case of the stolen painting.");
        printf("Your appointment has been scheduled.\n");
    } else {
        printf("Sorry, that time is not available.\n");
    }

    //Sherlock Holmes thanks Dr. Watson for his time.
    printf("Thank you for your time, Dr. Watson.\n");

    //Sherlock Holmes exits the room.
    printf("Good day, Dr. Watson.\n");

    return 0;
}