//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    time_t start_time;
    time_t end_time;
} appointment_t;

int num_appointments = 0;
appointment_t appointments[MAX_APPOINTMENTS];

void add_appointment(appointment_t *appt) {
    num_appointments++;
    appointments[num_appointments - 1] = *appt;
}

void print_appointments() {
    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s -> %s\n", appointments[i].name, ctime(&appointments[i].start_time));
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Appointment Scheduler!\n");
    while (1) {
        printf("Please choose an option:\n");
        printf("1. Add appointment\n");
        printf("2. Print appointments\n");
        printf("3. Exit\n");

        int choice = rand() % 3;

        switch (choice) {
            case 0:
                // Add appointment
                char name[MAX_NAME_LEN];
                printf("Enter name: ");
                scanf("%s", name);
                time_t start_time = time(NULL) + rand() % 86400; // Add a random time between 0 and 24 hours
                time_t end_time = start_time + 3600; // 1 hour duration
                add_appointment(&(appointment_t){
                   .name = name,
                   .start_time = start_time,
                   .end_time = end_time
                });
                break;
            case 1:
                // Print appointments
                print_appointments();
                break;
            case 2:
                // Exit
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}