//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct appointment {
    int startTime;
    int endTime;
    int duration;
    char* name;
    char* purpose;
} appointment;

void printAppointments(appointment appointments[], int numAppointments) {
    for (int i = 0; i < numAppointments; i++) {
        printf("Name: %s, Start Time: %d, End Time: %d, Duration: %d, Purpose: %s\n",
                appointments[i].name, appointments[i].startTime, appointments[i].endTime, appointments[i].duration, appointments[i].purpose);
    }
}

void scheduleAppointment(appointment appointments[], int numAppointments, int startTime, int duration, char* name, char* purpose) {
    for (int i = 0; i < numAppointments; i++) {
        if (appointments[i].startTime >= startTime && appointments[i].endTime < startTime + duration) {
            printf("Appointment already exists during the requested time.\n");
            return;
        }
    }
    appointments[numAppointments].startTime = startTime;
    appointments[numAppointments].endTime = startTime + duration;
    appointments[numAppointments].duration = duration;
    appointments[numAppointments].name = name;
    appointments[numAppointments].purpose = purpose;
    numAppointments++;
}

int main() {
    int numAppointments = 0;
    appointment appointments[100];

    while (1) {
        char command[100];
        printf("Enter command (add, list, exit): ");
        fgets(command, sizeof(command), stdin);

        char* token;
        token = strtok(command, " ");
        while (token!= NULL) {
            if (strcmp(token, "add") == 0) {
                char* name;
                char* purpose;
                int startTime;
                int duration;

                token = strtok(NULL, " ");
                startTime = atoi(token);
                token = strtok(NULL, " ");
                duration = atoi(token);
                token = strtok(NULL, " ");
                name = token;
                token = strtok(NULL, " ");
                purpose = token;

                scheduleAppointment(appointments, numAppointments, startTime, duration, name, purpose);
            } else if (strcmp(token, "list") == 0) {
                printAppointments(appointments, numAppointments);
            } else if (strcmp(token, "exit") == 0) {
                break;
            }
            token = strtok(NULL, " ");
        }
    }

    return 0;
}