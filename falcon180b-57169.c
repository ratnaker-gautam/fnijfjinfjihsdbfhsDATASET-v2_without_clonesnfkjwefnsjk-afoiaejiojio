//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    int year, month, day, hour, minute;
} appointment;

int main() {
    int choice, i, j, found = 0;
    appointment app[MAX_APPOINTMENTS];
    time_t now;

    srand(time(NULL));

    for (i = 0; i < MAX_APPOINTMENTS; i++) {
        app[i].name[0] = '\0';
    }

    while (1) {
        printf("\nWelcome to the Funky Appointment Scheduler!\n");
        printf("Please choose an option:\n");
        printf("1. Add appointment\n");
        printf("2. View appointments\n");
        printf("3. Delete appointment\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (found == 0) {
                    printf("No appointments found. Adding a random one...\n");
                    strcpy(app[0].name, "Dr. Funkenstein");
                    app[0].year = rand() % 100 + 1900;
                    app[0].month = rand() % 12 + 1;
                    app[0].day = rand() % 28 + 1;
                    app[0].hour = rand() % 24;
                    app[0].minute = rand() % 60;
                    found = 1;
                } else {
                    printf("Sorry, maximum number of appointments reached.\n");
                }
                break;
            case 2:
                if (found == 0) {
                    printf("No appointments found.\n");
                } else {
                    printf("\nAppointments:\n");
                    for (i = 0; i < MAX_APPOINTMENTS; i++) {
                        if (app[i].name[0]!= '\0') {
                            printf("%s on %04d-%02d-%02d %02d:%02d\n",
                                    app[i].name,
                                    app[i].year,
                                    app[i].month,
                                    app[i].day,
                                    app[i].hour,
                                    app[i].minute);
                        }
                    }
                }
                break;
            case 3:
                if (found == 0) {
                    printf("No appointments found.\n");
                } else {
                    printf("Enter name of appointment to delete: ");
                    scanf("%s", app[0].name);
                    for (i = 0; i < MAX_APPOINTMENTS; i++) {
                        if (strcmp(app[i].name, app[0].name) == 0) {
                            strcpy(app[i].name, "");
                            found = 0;
                            break;
                        }
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}