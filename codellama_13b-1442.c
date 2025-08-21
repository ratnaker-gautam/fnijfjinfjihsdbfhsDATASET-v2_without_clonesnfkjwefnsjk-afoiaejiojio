//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 10
#define MAX_CLIENTS 5

typedef struct {
    char name[50];
    int time;
} Appointment;

typedef struct {
    char name[50];
    int appointment_count;
    Appointment appointments[MAX_APPOINTMENTS];
} Client;

void schedule_appointment(Client clients[], int client_count, Appointment appointment) {
    int i;
    for (i = 0; i < client_count; i++) {
        if (clients[i].appointment_count < MAX_APPOINTMENTS) {
            clients[i].appointments[clients[i].appointment_count] = appointment;
            clients[i].appointment_count++;
            break;
        }
    }
}

int main() {
    Client clients[MAX_CLIENTS] = {
        {"John Doe", 0},
        {"Jane Doe", 0},
        {"Bob Smith", 0},
        {"Alice Brown", 0},
        {"David Johnson", 0}
    };

    Appointment appointments[MAX_APPOINTMENTS] = {
        {"John Doe", 10},
        {"Jane Doe", 11},
        {"Bob Smith", 12},
        {"Alice Brown", 13},
        {"David Johnson", 14},
        {"John Doe", 15},
        {"Jane Doe", 16},
        {"Bob Smith", 17},
        {"Alice Brown", 18},
        {"David Johnson", 19}
    };

    int i, j;
    for (i = 0; i < MAX_CLIENTS; i++) {
        for (j = 0; j < MAX_APPOINTMENTS; j++) {
            if (clients[i].name == appointments[j].name) {
                schedule_appointment(clients, MAX_CLIENTS, appointments[j]);
            }
        }
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        printf("Client %s has %d appointment(s):\n", clients[i].name, clients[i].appointment_count);
        for (j = 0; j < clients[i].appointment_count; j++) {
            printf("\tAppointment %d: %s at %d\n", j + 1, clients[i].appointments[j].name, clients[i].appointments[j].time);
        }
    }

    return 0;
}