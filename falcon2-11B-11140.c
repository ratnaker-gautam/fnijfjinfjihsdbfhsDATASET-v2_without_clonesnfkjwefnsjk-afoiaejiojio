//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_APPOINTMENTS 10
#define MAX_NUM_DAYS 7
#define MAX_NUM_HOURS 24
#define MAX_NUM_MINUTES 60

#define MAX_NUM_WORKERS 5
#define MAX_NUM_OFFICES 3
#define MAX_NUM_PHONES 5

typedef struct {
    char name[30];
    char phone_number[30];
    char office[30];
    char day[30];
    char start_time[30];
    char end_time[30];
} appointment_t;

typedef struct {
    char name[30];
    char phone_number[30];
    char office[30];
} worker_t;

typedef struct {
    char name[30];
    char phone_number[30];
} office_t;

typedef struct {
    char name[30];
    char phone_number[30];
} phone_t;

int main() {
    // Initialize variables
    appointment_t appointments[MAX_NUM_APPOINTMENTS];
    worker_t workers[MAX_NUM_WORKERS];
    office_t offices[MAX_NUM_OFFICES];
    phone_t phones[MAX_NUM_PHONES];

    // Create appointments
    for (int i = 0; i < MAX_NUM_APPOINTMENTS; i++) {
        strcpy(appointments[i].name, "Appointment ");
        strcat(appointments[i].name, i + 1);
        strcpy(appointments[i].phone_number, "");
        strcpy(appointments[i].office, "");
        strcpy(appointments[i].day, "");
        strcpy(appointments[i].start_time, "");
        strcpy(appointments[i].end_time, "");
    }

    // Create workers
    for (int i = 0; i < MAX_NUM_WORKERS; i++) {
        strcpy(workers[i].name, "Worker ");
        strcat(workers[i].name, i + 1);
        strcpy(workers[i].phone_number, "");
        strcpy(workers[i].office, "");
    }

    // Create offices
    for (int i = 0; i < MAX_NUM_OFFICES; i++) {
        strcpy(offices[i].name, "Office ");
        strcat(offices[i].name, i + 1);
        strcpy(offices[i].phone_number, "");
    }

    // Create phones
    for (int i = 0; i < MAX_NUM_PHONES; i++) {
        strcpy(phones[i].name, "Phone ");
        strcat(phones[i].name, i + 1);
        strcpy(phones[i].phone_number, "");
    }

    // Schedule appointments
    srand(time(NULL));
    int appointment_index = 0;
    int worker_index = 0;
    int office_index = 0;
    int phone_index = 0;

    while (appointment_index < MAX_NUM_APPOINTMENTS) {
        // Assign appointment to a worker
        int worker_id = rand() % MAX_NUM_WORKERS;
        strcpy(appointments[appointment_index].phone_number, phones[worker_index].phone_number);
        strcpy(appointments[appointment_index].office, offices[office_index].name);
        strcpy(appointments[appointment_index].day, "Monday");
        strcpy(appointments[appointment_index].start_time, "10:00 AM");
        strcpy(appointments[appointment_index].end_time, "11:00 AM");

        worker_index++;
        appointment_index++;

        // Assign worker to an office
        if (worker_index < MAX_NUM_WORKERS) {
            int office_id = rand() % MAX_NUM_OFFICES;
            strcpy(workers[worker_index].office, offices[office_index].name);
            worker_index++;
        }

        // Assign office to a phone
        if (office_index < MAX_NUM_OFFICES) {
            int phone_id = rand() % MAX_NUM_PHONES;
            strcpy(offices[office_index].phone_number, phones[phone_index].phone_number);
            office_index++;
        }

        // Assign phone to a worker
        if (phone_index < MAX_NUM_PHONES) {
            int worker_id = rand() % MAX_NUM_WORKERS;
            strcpy(phones[phone_index].name, workers[worker_index].name);
            phone_index++;
        }
    }

    // Print appointments
    for (int i = 0; i < MAX_NUM_APPOINTMENTS; i++) {
        printf("%s, %s, %s, %s, %s, %s, %s, %s\n", appointments[i].name, appointments[i].phone_number, appointments[i].office, appointments[i].day, appointments[i].start_time, appointments[i].end_time, workers[i % MAX_NUM_WORKERS].name, offices[i % MAX_NUM_OFFICES].name);
    }

    // Print workers
    for (int i = 0; i < MAX_NUM_WORKERS; i++) {
        printf("%s, %s, %s\n", workers[i].name, workers[i].phone_number, workers[i].office);
    }

    // Print offices
    for (int i = 0; i < MAX_NUM_OFFICES; i++) {
        printf("%s, %s\n", offices[i].name, offices[i].phone_number);
    }

    // Print phones
    for (int i = 0; i < MAX_NUM_PHONES; i++) {
        printf("%s, %s\n", phones[i].name, phones[i].phone_number);
    }

    return 0;
}