//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: thoughtful
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_APPOINTMENTS 100
#define MAX_TIME_SLOTS 24

// Appointment structure
typedef struct Appointment {
    char name[50];
    int time_slot;
    char notes[100];
} Appointment;

// Time slot structure
typedef struct TimeSlot {
    int start_time;
    int end_time;
    bool available;
} TimeSlot;

// Appointment scheduler structure
typedef struct AppointmentScheduler {
    Appointment appointments[MAX_APPOINTMENTS];
    int num_appointments;
    TimeSlot time_slots[MAX_TIME_SLOTS];
    int num_time_slots;
} AppointmentScheduler;

// Initialize the appointment scheduler
void init_appointment_scheduler(AppointmentScheduler *scheduler) {
    scheduler->num_appointments = 0;
    scheduler->num_time_slots = 0;
}

// Add a time slot to the appointment scheduler
void add_time_slot(AppointmentScheduler *scheduler, int start_time, int end_time) {
    if (scheduler->num_time_slots >= MAX_TIME_SLOTS) {
        printf("Error: Maximum number of time slots reached.\n");
        return;
    }
    TimeSlot new_time_slot = {start_time, end_time, true};
    scheduler->time_slots[scheduler->num_time_slots] = new_time_slot;
    scheduler->num_time_slots++;
}

// Add an appointment to the appointment scheduler
void add_appointment(AppointmentScheduler *scheduler, char *name, int time_slot, char *notes) {
    if (scheduler->num_appointments >= MAX_APPOINTMENTS) {
        printf("Error: Maximum number of appointments reached.\n");
        return;
    }
    if (time_slot >= scheduler->num_time_slots || !scheduler->time_slots[time_slot].available) {
        printf("Error: Invalid time slot.\n");
        return;
    }
    Appointment new_appointment = {name, time_slot, notes};
    scheduler->appointments[scheduler->num_appointments] = new_appointment;
    scheduler->num_appointments++;
    scheduler->time_slots[time_slot].available = false;
}

// Remove an appointment from the appointment scheduler
void remove_appointment(AppointmentScheduler *scheduler, int index) {
    if (index < 0 || index >= scheduler->num_appointments) {
        printf("Error: Invalid appointment index.\n");
        return;
    }
    Appointment removed_appointment = scheduler->appointments[index];
    for (int i = index; i < scheduler->num_appointments - 1; i++) {
        scheduler->appointments[i] = scheduler->appointments[i + 1];
    }
    scheduler->num_appointments--;
    scheduler->time_slots[removed_appointment.time_slot].available = true;
}

// Print the appointment scheduler
void print_appointment_scheduler(AppointmentScheduler *scheduler) {
    printf("Appointments:\n");
    for (int i = 0; i < scheduler->num_appointments; i++) {
        Appointment appointment = scheduler->appointments[i];
        printf("  - Name: %s\n", appointment.name);
        printf("  - Time slot: %d\n", appointment.time_slot);
        printf("  - Notes: %s\n", appointment.notes);
    }
    printf("\nTime slots:\n");
    for (int i = 0; i < scheduler->num_time_slots; i++) {
        TimeSlot time_slot = scheduler->time_slots[i];
        printf("  - Start time: %d\n", time_slot.start_time);
        printf("  - End time: %d\n", time_slot.end_time);
        printf("  - Available: %s\n", time_slot.available ? "Yes" : "No");
    }
}

// Main function
int main() {
    // Create an appointment scheduler
    AppointmentScheduler scheduler;
    init_appointment_scheduler(&scheduler);

    // Add some time slots
    add_time_slot(&scheduler, 9, 12);
    add_time_slot(&scheduler, 13, 16);
    add_time_slot(&scheduler, 17, 20);

    // Add some appointments
    add_appointment(&scheduler, "John Doe", 0, "Initial consultation");
    add_appointment(&scheduler, "Jane Smith", 1, "Follow-up appointment");
    add_appointment(&scheduler, "Bob Jones", 2, "Surgery consultation");

    // Print the appointment scheduler
    print_appointment_scheduler(&scheduler);

    return 0;
}