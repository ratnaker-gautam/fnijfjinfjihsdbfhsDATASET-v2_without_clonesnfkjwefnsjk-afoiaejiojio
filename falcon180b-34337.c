//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_APPOINTMENTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MINUTES_IN_HOUR 60

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t start_time;
    time_t end_time;
} Appointment;

int main() {
    int num_appointments = 0;
    Appointment appointments[MAX_APPOINTMENTS];
    char input_buffer[1024];
    time_t current_time;
    struct tm current_tm;

    time(&current_time);
    localtime_r(&current_time, &current_tm);

    while (num_appointments < MAX_APPOINTMENTS) {
        printf("Enter appointment name (max %d characters): ", MAX_NAME_LENGTH - 1);
        fgets(input_buffer, sizeof(input_buffer), stdin);
        strcpy(appointments[num_appointments].name, input_buffer);

        printf("Enter appointment description (max %d characters): ", MAX_DESCRIPTION_LENGTH - 1);
        fgets(input_buffer, sizeof(input_buffer), stdin);
        strcpy(appointments[num_appointments].description, input_buffer);

        printf("Enter start time (YYYY-MM-DD HH:MM:SS): ");
        fgets(input_buffer, sizeof(input_buffer), stdin);
        strptime(input_buffer, "%Y-%m-%d %H:%M:%S", &appointments[num_appointments].start_time);

        printf("Enter end time (YYYY-MM-DD HH:MM:SS): ");
        fgets(input_buffer, sizeof(input_buffer), stdin);
        strptime(input_buffer, "%Y-%m-%d %H:%M:%S", &appointments[num_appointments].end_time);

        if (appointments[num_appointments].start_time >= appointments[num_appointments].end_time) {
            printf("Invalid appointment times\n");
            num_appointments--;
        } else {
            num_appointments++;
        }
    }

    printf("Appointments:\n");
    for (int i = 0; i < num_appointments; i++) {
        printf("%s - %s (%s - %s)\n", appointments[i].name, appointments[i].description, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
    }

    return 0;
}