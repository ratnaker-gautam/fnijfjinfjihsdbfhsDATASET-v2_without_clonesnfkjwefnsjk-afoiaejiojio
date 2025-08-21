//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the appointment struct
typedef struct appointment {
    int id;
    char *name;
    char *description;
    time_t start_time;
    time_t end_time;
} appointment_t;

// Define the appointment schedule struct
typedef struct appointment_schedule {
    appointment_t *appointments[MAX_APPOINTMENTS];
    int num_appointments;
} appointment_schedule_t;

// Define the thread data struct
typedef struct thread_data {
    appointment_schedule_t *schedule;
    int start_index;
    int end_index;
} thread_data_t;

// Function to create a new appointment
appointment_t *create_appointment(int id, char *name, char *description, time_t start_time, time_t end_time) {
    appointment_t *appointment = (appointment_t *)malloc(sizeof(appointment_t));
    appointment->id = id;
    appointment->name = name;
    appointment->description = description;
    appointment->start_time = start_time;
    appointment->end_time = end_time;
    return appointment;
}

// Function to add an appointment to the schedule
void add_appointment(appointment_schedule_t *schedule, appointment_t *appointment) {
    schedule->appointments[schedule->num_appointments] = appointment;
    schedule->num_appointments++;
}

// Function to print the schedule
void print_schedule(appointment_schedule_t *schedule) {
    for (int i = 0; i < schedule->num_appointments; i++) {
        appointment_t *appointment = schedule->appointments[i];
        printf("Appointment %d: %s (%s) from %s to %s\n", appointment->id, appointment->name, appointment->description, ctime(&appointment->start_time), ctime(&appointment->end_time));
    }
}

// Function to sort the schedule by start time
void sort_schedule(appointment_schedule_t *schedule) {
    for (int i = 0; i < schedule->num_appointments - 1; i++) {
        for (int j = i + 1; j < schedule->num_appointments; j++) {
            if (schedule->appointments[i]->start_time > schedule->appointments[j]->start_time) {
                appointment_t *temp = schedule->appointments[i];
                schedule->appointments[i] = schedule->appointments[j];
                schedule->appointments[j] = temp;
            }
        }
    }
}

// Function to find a free time slot in the schedule
time_t find_free_time_slot(appointment_schedule_t *schedule, time_t start_time, time_t end_time) {
    for (int i = 0; i < schedule->num_appointments; i++) {
        appointment_t *appointment = schedule->appointments[i];
        if (appointment->start_time > start_time && appointment->start_time < end_time) {
            return -1;
        }
        if (appointment->end_time > start_time && appointment->end_time < end_time) {
            return -1;
        }
    }
    return start_time;
}

// Function to schedule an appointment
void schedule_appointment(appointment_schedule_t *schedule, appointment_t *appointment) {
    // Sort the schedule by start time
    sort_schedule(schedule);

    // Find a free time slot
    time_t free_time_slot = find_free_time_slot(schedule, appointment->start_time, appointment->end_time);

    // If a free time slot was found, add the appointment to the schedule
    if (free_time_slot != -1) {
        add_appointment(schedule, appointment);
    }
}

// Function to remove an appointment from the schedule
void remove_appointment(appointment_schedule_t *schedule, int id) {
    for (int i = 0; i < schedule->num_appointments; i++) {
        appointment_t *appointment = schedule->appointments[i];
        if (appointment->id == id) {
            // Move all the appointments after the one to be removed up one index
            for (int j = i + 1; j < schedule->num_appointments; j++) {
                schedule->appointments[j - 1] = schedule->appointments[j];
            }
            // Decrement the number of appointments
            schedule->num_appointments--;
            break;
        }
    }
}

// Function to create a thread
void *create_thread(void *arg) {
    // Get the thread data
    thread_data_t *data = (thread_data_t *)arg;

    // Schedule the appointments for the given range of indices
    for (int i = data->start_index; i < data->end_index; i++) {
        schedule_appointment(data->schedule, data->schedule->appointments[i]);
    }

    // Return NULL
    return NULL;
}

// Main function
int main() {
    // Create an appointment schedule
    appointment_schedule_t schedule;
    schedule.num_appointments = 0;

    // Create some appointments
    appointment_t *appointment1 = create_appointment(1, "John Doe", "Meeting", time(NULL), time(NULL) + 3600);
    appointment_t *appointment2 = create_appointment(2, "Jane Doe", "Interview", time(NULL) + 3600, time(NULL) + 7200);
    appointment_t *appointment3 = create_appointment(3, "John Smith", "Consultation", time(NULL) + 7200, time(NULL) + 10800);

    // Add the appointments to the schedule
    add_appointment(&schedule, appointment1);
    add_appointment(&schedule, appointment2);
    add_appointment(&schedule, appointment3);

    // Print the schedule
    printf("Initial schedule:\n");
    print_schedule(&schedule);

    // Create a thread pool
    pthread_t threads[4];

    // Divide the appointments into four equal parts
    int num_parts = 4;
    int appointments_per_part = schedule.num_appointments / num_parts;

    // Create a thread for each part
    for (int i = 0; i < num_parts; i++) {
        thread_data_t *data = (thread_data_t *)malloc(sizeof(thread_data_t));
        data->schedule = &schedule;
        data->start_index = i * appointments_per_part;
        data->end_index = (i + 1) * appointments_per_part;
        pthread_create(&threads[i], NULL, create_thread, data);
    }

    // Join the threads
    for (int i = 0; i < num_parts; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the updated schedule
    printf("Updated schedule:\n");
    print_schedule(&schedule);

    // Remove an appointment from the schedule
    remove_appointment(&schedule, 2);

    // Print the updated schedule
    printf("Updated schedule after removing appointment 2:\n");
    print_schedule(&schedule);

    // Free the appointments
    free(appointment1);
    free(appointment2);
    free(appointment3);

    // Return 0
    return 0;
}