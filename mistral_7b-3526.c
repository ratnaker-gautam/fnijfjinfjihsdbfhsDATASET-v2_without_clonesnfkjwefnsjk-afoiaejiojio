//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_APPOINTMENTS 10
#define APPOINTMENT_SIZE 100

typedef struct {
    char name[50];
    int start_time;
    int end_time;
} Appointment;

int main() {
    int fd, i, j;
    char fileName[50];
    Appointment appointments[MAX_APPOINTMENTS];

    // Initialize file name
    strcpy(fileName, "appointments.dat");

    // Initialize file for writing
    fd = open(fileName, O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    // Check for errors
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Write header to file
    fwrite("Name,StartTime,EndTime\n", 18, 1, fd);

    // Schedule appointments
    for (i = 0; i < MAX_APPOINTMENTS; i++) {
        printf("Enter name for appointment %d: ", i + 1);
        scanf("%s", appointments[i].name);

        printf("Enter start time for appointment %d: ", i + 1);
        scanf("%d", &appointments[i].start_time);

        printf("Enter end time for appointment %d: ", i + 1);
        scanf("%d", &appointments[i].end_time);

        // Check for conflicts
        for (j = 0; j < i; j++) {
            if (appointments[i].start_time < appointments[j].end_time ||
                appointments[i].end_time > appointments[j].start_time) {
                printf("Appointment %d conflicts with appointment %d. Please try again.\n", i + 1, j + 1);
                i--;
                break;
            }
        }

        // Write appointment to file
        fwrite(&appointments[i], sizeof(Appointment), 1, fd);
        printf("Appointment %d scheduled.\n", i + 1);
    }

    // Close file
    close(fd);

    // Display scheduled appointments
    fd = open(fileName, O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    printf("\nScheduled Appointments:\n");
    printf("%-10s %-10s %-10s\n", "Name", "Start Time", "End Time");

    while (read(fd, &appointments[i], sizeof(Appointment)) > 0) {
        printf("%-10s %-10d %-10d\n", appointments[i].name, appointments[i].start_time, appointments[i].end_time);
        i++;
    }

    close(fd);

    return 0;
}