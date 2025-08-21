//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_APPOINTMENTS 100
#define MAX_USERS 10

typedef struct {
    int id;
    char name[50];
    int num_appointments;
    struct tm *appointment_times[MAX_APPOINTMENTS];
} User;

typedef struct {
    int id;
    char name[50];
    int num_users;
    User users[MAX_USERS];
} Appointment;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *user_thread(void *arg) {
    User *user = (User *) arg;
    int i;

    for (i = 0; i < user->num_appointments; i++) {
        struct tm *appointment_time = user->appointment_times[i];
        time_t now = time(NULL);
        if (difftime(now, mktime(appointment_time)) <= 0) {
            printf("User %s has an appointment at %s\n", user->name, ctime(&now));
        }
    }

    pthread_exit(NULL);
}

void *appointment_thread(void *arg) {
    Appointment *appointment = (Appointment *) arg;
    int i, j;

    for (i = 0; i < appointment->num_users; i++) {
        User *user = &appointment->users[i];
        pthread_t thread_id;

        for (j = 0; j < user->num_appointments; j++) {
            struct tm *appointment_time = user->appointment_times[j];
            time_t now = time(NULL);

            if (difftime(now, mktime(appointment_time)) <= 0) {
                pthread_create(&thread_id, NULL, user_thread, user);
            }
        }
    }

    pthread_exit(NULL);
}

int main() {
    int i, j;

    Appointment appointment;
    appointment.id = 1;
    appointment.name[0] = '\0';
    appointment.num_users = 0;

    for (i = 0; i < MAX_USERS; i++) {
        User user;
        user.id = i + 1;
        user.name[0] = '\0';
        user.num_appointments = 0;

        for (j = 0; j < MAX_APPOINTMENTS; j++) {
            struct tm appointment_time;
            time_t now = time(NULL);

            appointment_time.tm_sec = 0;
            appointment_time.tm_min = 0;
            appointment_time.tm_hour = 12;
            appointment_time.tm_mday = 1;
            appointment_time.tm_mon = 0;
            appointment_time.tm_year = 2022 - 1900;
            appointment_time.tm_isdst = -1;

            mktime(&appointment_time);

            user.appointment_times[j] = &appointment_time;
            user.num_appointments++;
        }

        appointment.users[appointment.num_users++] = user;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, appointment_thread, &appointment);

    pthread_join(thread_id, NULL);

    return 0;
}