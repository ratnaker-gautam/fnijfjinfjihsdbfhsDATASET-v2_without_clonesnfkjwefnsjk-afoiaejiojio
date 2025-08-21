//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 20
#define MAX_EMAIL_LENGTH 100
#define MAX_MESSAGE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    time_t appointment_time;
} Appointment;

void print_appointments(Appointment* appointments, int num_appointments) {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s (%s, %s, %s)\n", appointments[i].name, appointments[i].phone, appointments[i].email, ctime(&appointments[i].appointment_time));
    }
}

int main() {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments = 0;

    char input[MAX_MESSAGE_LENGTH];
    while (fgets(input, MAX_MESSAGE_LENGTH, stdin)!= NULL) {
        if (strlen(input) == 0) {
            continue;
        }

        char* name = strtok(input, " ");
        char* phone = strtok(NULL, " ");
        char* email = strtok(NULL, " ");
        char* message = strtok(NULL, " ");

        if (name == NULL || phone == NULL || email == NULL || message == NULL) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        time_t appointment_time = time(NULL) + 60*60*24; // Set appointment time to 24 hours from now

        strcpy(appointments[num_appointments].name, name);
        strcpy(appointments[num_appointments].phone, phone);
        strcpy(appointments[num_appointments].email, email);
        strcpy(appointments[num_appointments].message, message);
        appointments[num_appointments].appointment_time = appointment_time;

        num_appointments++;
    }

    printf("You have %d appointments:\n", num_appointments);
    print_appointments(appointments, num_appointments);

    return 0;
}