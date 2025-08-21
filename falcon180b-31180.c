//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    int age;
    time_t appointment_time;
} appointment;

void surrealistic_appointment_scheduler() {
    int i, j, choice;
    appointment appointments[MAX_APPOINTMENTS];

    for (i = 0; i < MAX_APPOINTMENTS; i++) {
        appointments[i].name[0] = '\0';
        appointments[i].age = 0;
        appointments[i].appointment_time = 0;
    }

    while (1) {
        printf("Surrealistic Appointment Scheduler\n");
        printf("1. Schedule an appointment\n");
        printf("2. Cancel an appointment\n");
        printf("3. View appointments\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", appointments[0].name);
                printf("Enter age: ");
                scanf("%d", &appointments[0].age);
                appointments[0].appointment_time = time(NULL) + (rand() % 86400); // Randomly schedule appointment between now and 24 hours from now
                printf("Appointment scheduled for %s at %s\n", appointments[0].name, ctime(&appointments[0].appointment_time));
                break;
            case 2:
                printf("Enter name of appointment to cancel: ");
                scanf("%s", appointments[0].name);
                for (i = 0; i < MAX_APPOINTMENTS; i++) {
                    if (strcmp(appointments[i].name, appointments[0].name) == 0) {
                        appointments[i].name[0] = '\0';
                        appointments[i].age = 0;
                        appointments[i].appointment_time = 0;
                        printf("Appointment canceled for %s\n", appointments[0].name);
                        break;
                    }
                }
                break;
            case 3:
                printf("Appointments:\n");
                for (i = 0; i < MAX_APPOINTMENTS; i++) {
                    if (appointments[i].name[0]!= '\0') {
                        printf("%s (%d years old) at %s\n", appointments[i].name, appointments[i].age, ctime(&appointments[i].appointment_time));
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}

int main() {
    surrealistic_appointment_scheduler();
    return 0;
}