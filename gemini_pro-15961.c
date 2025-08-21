//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

// Define the maximum number of appointments that can be scheduled
#define MAX_APPOINTMENTS 10

// Define the maximum number of threads that can be used to schedule appointments
#define MAX_THREADS 4

// Define the semaphore that will be used to protect the shared data
sem_t semaphore;

// Define the mutex that will be used to protect the shared data
pthread_mutex_t mutex;

// Define the condition variable that will be used to wait for the shared data to be updated
pthread_cond_t condition_variable;

// Define the data structure that will be used to store the appointments
typedef struct appointment {
  char *name;
  time_t time;
} appointment_t;

// Define the data structure that will be used to store the list of appointments
typedef struct appointment_list {
  appointment_t *appointments[MAX_APPOINTMENTS];
  int count;
} appointment_list_t;

// Define the function that will be used to create a new appointment
appointment_t *create_appointment(char *name, time_t time) {
  appointment_t *appointment = malloc(sizeof(appointment_t));
  appointment->name = name;
  appointment->time = time;
  return appointment;
}

// Define the function that will be used to add an appointment to the list of appointments
void add_appointment(appointment_list_t *list, appointment_t *appointment) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Add the appointment to the list
  list->appointments[list->count++] = appointment;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Signal the condition variable
  pthread_cond_signal(&condition_variable);
}

// Define the function that will be used to remove an appointment from the list of appointments
void remove_appointment(appointment_list_t *list, appointment_t *appointment) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Remove the appointment from the list
  for (int i = 0; i < list->count; i++) {
    if (list->appointments[i] == appointment) {
      list->appointments[i] = list->appointments[list->count - 1];
      list->count--;
      break;
    }
  }

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Signal the condition variable
  pthread_cond_signal(&condition_variable);
}

// Define the function that will be used to get the next appointment from the list of appointments
appointment_t *get_next_appointment(appointment_list_t *list) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Wait for the condition variable to be signaled
  while (list->count == 0) {
    pthread_cond_wait(&condition_variable, &mutex);
  }

  // Get the next appointment from the list
  appointment_t *appointment = list->appointments[0];

  // Remove the appointment from the list
  for (int i = 0; i < list->count; i++) {
    list->appointments[i] = list->appointments[i + 1];
  }
  list->count--;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return appointment;
}

// Define the function that will be used by the threads to schedule appointments
void *schedule_appointments(void *arg) {
  // Get the list of appointments from the argument
  appointment_list_t *list = (appointment_list_t *)arg;

  // Loop forever
  while (1) {
    // Lock the semaphore
    sem_wait(&semaphore);

    // Get the next appointment from the list
    appointment_t *appointment = get_next_appointment(list);

    // Schedule the appointment
    printf("Scheduling appointment for %s at %ld\n", appointment->name, appointment->time);

    // Unlock the semaphore
    sem_post(&semaphore);

    // Free the appointment
    free(appointment);
  }

  return NULL;
}

// Define the main function
int main() {
  // Initialize the semaphore
  sem_init(&semaphore, 0, 1);

  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Initialize the condition variable
  pthread_cond_init(&condition_variable, NULL);

  // Create the list of appointments
  appointment_list_t list;
  list.count = 0;

  // Create the threads
  pthread_t threads[MAX_THREADS];
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_create(&threads[i], NULL, schedule_appointments, &list);
  }

  // Add some appointments to the list
  add_appointment(&list, create_appointment("John Doe", time(NULL) + 3600));
  add_appointment(&list, create_appointment("Jane Doe", time(NULL) + 7200));
  add_appointment(&list, create_appointment("Jack Doe", time(NULL) + 10800));

  // Wait for the threads to finish
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the semaphore
  sem_destroy(&semaphore);

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Destroy the condition variable
  pthread_cond_destroy(&condition_variable);

  return 0;
}