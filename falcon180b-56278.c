//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DATE_LENGTH 20
#define MAX_TIME_LENGTH 20

struct appointment {
    char name[MAX_NAME_LENGTH];
    char date[MAX_DATE_LENGTH];
    char time[MAX_TIME_LENGTH];
};

int main() {
    int num_appointments = 0;
    struct appointment appointments[MAX_APPOINTMENTS];
    char input[MAX_NAME_LENGTH + MAX_DATE_LENGTH + MAX_TIME_LENGTH];
    char name[MAX_NAME_LENGTH];
    char date[MAX_DATE_LENGTH];
    char time[MAX_TIME_LENGTH];
    char delimiter = ',';

    printf("Welcome to the appointment scheduler!\n");
    printf("Enter appointments in the format: name,date,time\n");
    printf("Press enter to finish scheduling appointments.\n");

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (num_appointments >= MAX_APPOINTMENTS) {
            printf("Sorry, you have reached the maximum number of appointments (%d).\n", MAX_APPOINTMENTS);
            break;
        }
        int i = 0;
        while (input[i]!= delimiter) {
            name[i] = input[i];
            i++;
        }
        name[i] = '\0';
        i++;
        while (input[i]!= delimiter) {
            date[i - 1] = input[i];
            i++;
        }
        date[i - 1] = '\0';
        i++;
        while (input[i]!= delimiter) {
            time[i - 1] = input[i];
            i++;
        }
        time[i - 1] = '\0';
        strcpy(appointments[num_appointments].name, name);
        strcpy(appointments[num_appointments].date, date);
        strcpy(appointments[num_appointments].time, time);
        num_appointments++;
    }

    printf("Your appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s, %s, %s\n", appointments[i].name, appointments[i].date, appointments[i].time);
    }

    return 0;
}