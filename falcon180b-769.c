//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_APPOINTMENT_LENGTH 100

typedef struct {
    char name[MAX_APPOINTMENT_LENGTH];
    time_t start_time;
    time_t end_time;
} appointment;

appointment* appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

int main() {
    int choice;
    char input[MAX_APPOINTMENT_LENGTH];

    do {
        printf("1. Add appointment\n2. Remove appointment\n3. View appointments\n4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter appointment name: ");
                scanf("%s", input);
                printf("Enter start time (YYYY-MM-DD HH:MM:SS): ");
                scanf("%s", input);
                printf("Enter end time (YYYY-MM-DD HH:MM:SS): ");
                scanf("%s", input);
                add_appointment(input, input, input);
                break;
            case 2:
                printf("Enter appointment name to remove: ");
                scanf("%s", input);
                remove_appointment(input);
                break;
            case 3:
                view_appointments();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while(1);

    return 0;
}

void add_appointment(char* name, char* start_time, char* end_time) {
    if(num_appointments >= MAX_APPOINTMENTS) {
        printf("Cannot add appointment. Maximum number of appointments reached.\n");
        return;
    }

    struct tm start_tm, end_tm;
    strptime(start_time, "%Y-%m-%d %H:%M:%S", &start_tm);
    strptime(end_time, "%Y-%m-%d %H:%M:%S", &end_tm);

    time_t start = mktime(&start_tm);
    time_t end = mktime(&end_tm);

    appointment* new_appointment = (appointment*) malloc(sizeof(appointment));
    strcpy(new_appointment->name, name);
    new_appointment->start_time = start;
    new_appointment->end_time = end;

    appointments[num_appointments++] = new_appointment;
}

void remove_appointment(char* name) {
    int i;
    for(i=0; i<num_appointments; i++) {
        if(strcmp(appointments[i]->name, name) == 0) {
            free(appointments[i]);
            appointments[i] = NULL;
            num_appointments--;
            return;
        }
    }

    printf("Appointment not found.\n");
}

void view_appointments() {
    printf("Appointments:\n");
    for(int i=0; i<num_appointments; i++) {
        printf("%s\n", appointments[i]->name);
        printf("Start time: %s\n", ctime(&appointments[i]->start_time));
        printf("End time: %s\n\n", ctime(&appointments[i]->end_time));
    }
}