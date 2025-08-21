//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct {
    char name[50];
    char description[255];
    int start_time;
    int end_time;
} appointment_t;

appointment_t appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void print_appointment(appointment_t *appointment) {
    printf("%s, %s, %d, %d\n", appointment->name, appointment->description, appointment->start_time, appointment->end_time);
}

void print_all_appointments() {
    for (int i = 0; i < num_appointments; i++) {
        print_appointment(&appointments[i]);
    }
}

int cmpfunc(const void *a, const void *b) {
    appointment_t *appointment1 = (appointment_t *)a;
    appointment_t *appointment2 = (appointment_t *)b;
    return appointment1->start_time - appointment2->start_time;
}

void sort_appointments() {
    qsort(appointments, num_appointments, sizeof(appointment_t), cmpfunc);
}

int find_available_time(int start_time, int end_time) {
    for (int i = 0; i < num_appointments; i++) {
        if (appointments[i].start_time > end_time) {
            return appointments[i].start_time;
        } else if (appointments[i].end_time < start_time) {
            continue;
        } else {
            return -1;
        }
    }
    return end_time;
}

void schedule_appointment(appointment_t *appointment) {
    int available_time = find_available_time(appointment->start_time, appointment->end_time);
    if (available_time != -1) {
        appointments[num_appointments++] = *appointment;
        sort_appointments();
        printf("Appointment scheduled successfully.\n");
    } else {
        printf("Sorry, there is no available time for the requested appointment.\n");
    }
}

int main() {
    appointment_t appointment1 = {"John Doe", "Meeting with client", 1000, 1100};
    appointment_t appointment2 = {"Jane Smith", "Interview for new position", 1100, 1200};
    appointment_t appointment3 = {"Bob Smith", "Doctor's appointment", 1300, 1400};
    schedule_appointment(&appointment1);
    schedule_appointment(&appointment2);
    schedule_appointment(&appointment3);
    print_all_appointments();
    return 0;
}