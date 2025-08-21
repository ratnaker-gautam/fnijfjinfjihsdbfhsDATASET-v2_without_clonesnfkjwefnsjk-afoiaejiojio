//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    time_t appointment_time;
    int duration;
} Appointment;

void add_appointment(Appointment* appointments, int num_appointments, char* name, char* email, char* phone, time_t appointment_time, int duration) {
    if (num_appointments >= MAX_APPOINTMENTS) {
        printf("Sorry, no more appointments available.\n");
        return;
    }

    strcpy(appointments[num_appointments].name, name);
    strcpy(appointments[num_appointments].email, email);
    strcpy(appointments[num_appointments].phone, phone);
    appointments[num_appointments].appointment_time = appointment_time;
    appointments[num_appointments].duration = duration;

    num_appointments++;
}

void view_appointments(Appointment* appointments, int num_appointments) {
    printf("Name\tEmail\tPhone\tAppointment Time\tDuration\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s\t%s\t%s\t%s\t%d\n", appointments[i].name, appointments[i].email, appointments[i].phone, ctime(&appointments[i].appointment_time), appointments[i].duration);
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    while (1) {
        printf("1. Add appointment\n2. View appointments\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_NAME_LENGTH];
            char email[MAX_EMAIL_LENGTH];
            char phone[MAX_PHONE_LENGTH];
            time_t appointment_time;
            int duration;

            printf("Enter name: ");
            scanf("%s", name);

            printf("Enter email: ");
            scanf("%s", email);

            printf("Enter phone: ");
            scanf("%s", phone);

            printf("Enter appointment time (YYYY-MM-DD HH:MM:SS): ");
            scanf("%s", ctime(&appointment_time));

            printf("Enter duration in minutes: ");
            scanf("%d", &duration);

            add_appointment(appointments, num_appointments, name, email, phone, appointment_time, duration);
            break;

        case 2:
            view_appointments(appointments, num_appointments);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}