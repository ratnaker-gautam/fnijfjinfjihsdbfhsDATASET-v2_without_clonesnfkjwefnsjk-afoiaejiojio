//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct appointment {
    char name[50];
    char reason[100];
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int duration;
} appointment;

void print_appointment(appointment appt) {
    printf("Name: %s\n", appt.name);
    printf("Reason: %s\n", appt.reason);
    printf("Date: %d/%d/%d\n", appt.day, appt.month, appt.year);
    printf("Time: %d:%d\n", appt.hour, appt.minute);
    printf("Duration: %d minutes\n\n", appt.duration);
}

int compare_appointments(appointment appt1, appointment appt2) {
    if (appt1.year < appt2.year) {
        return -1;
    } else if (appt1.year > appt2.year) {
        return 1;
    } else {
        if (appt1.month < appt2.month) {
            return -1;
        } else if (appt1.month > appt2.month) {
            return 1;
        } else {
            if (appt1.day < appt2.day) {
                return -1;
            } else if (appt1.day > appt2.day) {
                return 1;
            } else {
                if (appt1.hour < appt2.hour) {
                    return -1;
                } else if (appt1.hour > appt2.hour) {
                    return 1;
                } else {
                    if (appt1.minute < appt2.minute) {
                        return -1;
                    } else if (appt1.minute > appt2.minute) {
                        return 1;
                    } else {
                        return 0;
                    }
                }
            }
        }
    }
}

int main() {
    appointment appointments[] = {
        {"John Doe", "Doctor's appointment", 15, 3, 2023, 10, 30, 60},
        {"Jane Doe", "Dentist appointment", 22, 3, 2023, 14, 0, 30},
        {"John Smith", "Haircut appointment", 1, 4, 2023, 16, 30, 45},
        {"Jane Smith", "Massage appointment", 8, 4, 2023, 10, 0, 60},
        {"John Jones", "Chiropractor appointment", 15, 4, 2023, 14, 30, 30},
        {"Jane Jones", "Acupuncture appointment", 22, 4, 2023, 16, 0, 45},
    };

    int num_appointments = sizeof(appointments) / sizeof(appointments[0]);

    // Sort the appointments by date and time
    qsort(appointments, num_appointments, sizeof(appointment), compare_appointments);

    // Print the sorted appointments
    for (int i = 0; i < num_appointments; i++) {
        print_appointment(appointments[i]);
    }

    return 0;
}