//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_APPOINTMENTS 100
#define MAX_USERS 10

typedef struct {
    int id;
    char name[32];
    int appointments[MAX_APPOINTMENTS];
} user_t;

typedef struct {
    int id;
    char name[32];
    int time;
    int user_id;
} appointment_t;

sem_t appointment_lock;
sem_t user_lock;
user_t users[MAX_USERS];
appointment_t appointments[MAX_APPOINTMENTS];

void init_users() {
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].id = i;
        strcpy(users[i].name, "User");
        for (int j = 0; j < MAX_APPOINTMENTS; j++) {
            users[i].appointments[j] = -1;
        }
    }
}

void init_appointments() {
    for (int i = 0; i < MAX_APPOINTMENTS; i++) {
        appointments[i].id = i;
        strcpy(appointments[i].name, "Appointment");
        appointments[i].time = 0;
        appointments[i].user_id = -1;
    }
}

void *user_thread(void *arg) {
    user_t *user = (user_t *)arg;

    while (1) {
        // Get a random appointment
        int appointment_id = rand() % MAX_APPOINTMENTS;

        // Lock the appointment
        sem_wait(&appointment_lock);

        // Check if the appointment is available
        if (appointments[appointment_id].user_id == -1) {
            // Book the appointment
            appointments[appointment_id].user_id = user->id;
            appointments[appointment_id].time = time(NULL);

            // Add the appointment to the user's list
            sem_wait(&user_lock);
            users[user->id].appointments[appointment_id] = appointments[appointment_id].id;
            sem_post(&user_lock);

            // Unlock the appointment
            sem_post(&appointment_lock);

            // Print a message
            printf("User %d booked appointment %d\n", user->id, appointment_id);
        } else {
            // Unlock the appointment
            sem_post(&appointment_lock);
        }

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return NULL;
}

int main() {
    // Initialize the users and appointments
    init_users();
    init_appointments();

    // Initialize the semaphores
    sem_init(&appointment_lock, 0, 1);
    sem_init(&user_lock, 0, 1);

    // Create the user threads
    pthread_t threads[MAX_USERS];
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_create(&threads[i], NULL, user_thread, &users[i]);
    }

    // Join the user threads
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphores
    sem_destroy(&appointment_lock);
    sem_destroy(&user_lock);

    return 0;
}