//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    int date;
    int time;
} appointment;

int main() {
    int choice, i, j;
    char name[50];
    appointment appointments[MAX_APPOINTMENTS];

    for(i = 0; i < MAX_APPOINTMENTS; i++) {
        strcpy(appointments[i].name, "Empty");
        appointments[i].date = 0;
        appointments[i].time = 0;
    }

    while(1) {
        printf("\nAppointment Scheduler\n");
        printf("1. Add appointment\n2. View appointments\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);

                for(i = 0; i < MAX_APPOINTMENTS; i++) {
                    if(strlen(appointments[i].name) == 0) {
                        strcpy(appointments[i].name, name);
                        printf("Enter date (dd/mm/yyyy): ");
                        scanf("%d/%d/%d", &appointments[i].date, &appointments[i].date + 1, &appointments[i].date + 2);
                        printf("Enter time (hh:mm): ");
                        scanf("%d:%d", &appointments[i].time, &appointments[i].time + 1);
                        break;
                    }
                }

                if(i == MAX_APPOINTMENTS) {
                    printf("No empty slots available.\n");
                }

                break;

            case 2:
                printf("\nAppointments:\n");
                for(i = 0; i < MAX_APPOINTMENTS; i++) {
                    if(strlen(appointments[i].name)!= 0) {
                        printf("%s - %d/%d/%d %d:%d\n", appointments[i].name, appointments[i].date, appointments[i].date + 1, appointments[i].date + 2, appointments[i].time, appointments[i].time + 1);
                    }
                }

                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}