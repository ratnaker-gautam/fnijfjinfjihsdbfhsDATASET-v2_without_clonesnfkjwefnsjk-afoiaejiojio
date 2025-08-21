//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    time_t appointment_time;
    int appointment_duration;
} appointment_t;

appointment_t appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_appointment() {
    printf("Enter name: ");
    scanf("%s", appointments[num_appointments].name);

    printf("Enter phone number: ");
    scanf("%s", appointments[num_appointments].phone);

    printf("Enter appointment time (YYYY-MM-DD HH:MM:SS): ");
    scanf("%s", appointments[num_appointments].appointment_time);

    printf("Enter appointment duration (in minutes): ");
    scanf("%d", &appointments[num_appointments].appointment_duration);

    num_appointments++;
}

void view_appointments() {
    if (num_appointments == 0) {
        printf("No appointments scheduled.\n");
        return;
    }

    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        time_t now = time(NULL);
        struct tm *appointment_tm = localtime(&appointments[i].appointment_time);
        struct tm *now_tm = localtime(&now);

        if (now_tm->tm_year < appointment_tm->tm_year ||
            (now_tm->tm_year == appointment_tm->tm_year && now_tm->tm_mon < appointment_tm->tm_mon) ||
            (now_tm->tm_year == appointment_tm->tm_year && now_tm->tm_mon == appointment_tm->tm_mon && now_tm->tm_mday < appointment_tm->tm_mday)) {
            continue;
        }

        printf("%s (%s) - %s\n", appointments[i].name, appointments[i].phone, ctime(&appointments[i].appointment_time));
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_APPOINTMENTS; i++) {
        appointments[i].appointment_time = 0;
    }

    int choice;
    do {
        printf("1. Add appointment\n2. View appointments\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_appointment();
                break;
            case 2:
                view_appointments();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}