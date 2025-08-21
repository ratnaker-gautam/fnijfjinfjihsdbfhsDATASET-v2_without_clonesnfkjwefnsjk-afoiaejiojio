//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: protected
/*
* appointment_scheduler.c
*
* A unique C Appointment Scheduler example program in a protected style
*
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_APPOINTMENTS 10

// Appointment structure
typedef struct {
  char name[MAX_NAME_LENGTH];
  int start_time;
  int end_time;
} Appointment;

// Function to add an appointment
void add_appointment(Appointment *appointments, int *num_appointments, char *name, int start_time, int end_time) {
  if (*num_appointments >= MAX_APPOINTMENTS) {
    printf("Maximum appointments reached.\n");
    return;
  }
  strcpy(appointments[*num_appointments].name, name);
  appointments[*num_appointments].start_time = start_time;
  appointments[*num_appointments].end_time = end_time;
  (*num_appointments)++;
}

// Function to delete an appointment
void delete_appointment(Appointment *appointments, int *num_appointments, int index) {
  if (index < 0 || index >= *num_appointments) {
    printf("Invalid index.\n");
    return;
  }
  for (int i = index; i < *num_appointments - 1; i++) {
    appointments[i] = appointments[i + 1];
  }
  (*num_appointments)--;
}

// Function to print the appointments
void print_appointments(Appointment *appointments, int num_appointments) {
  for (int i = 0; i < num_appointments; i++) {
    printf("Appointment %d: %s\n", i + 1, appointments[i].name);
    printf("Start time: %d\n", appointments[i].start_time);
    printf("End time: %d\n", appointments[i].end_time);
    printf("--------------------------------\n");
  }
}

int main() {
  Appointment appointments[MAX_APPOINTMENTS];
  int num_appointments = 0;

  // Add appointments
  add_appointment(appointments, &num_appointments, "Meeting", 10, 11);
  add_appointment(appointments, &num_appointments, "Lunch", 12, 13);
  add_appointment(appointments, &num_appointments, "Meeting", 14, 15);
  add_appointment(appointments, &num_appointments, "Dinner", 16, 17);
  add_appointment(appointments, &num_appointments, "Sleep", 20, 23);

  // Delete appointments
  delete_appointment(appointments, &num_appointments, 1);
  delete_appointment(appointments, &num_appointments, 3);

  // Print appointments
  print_appointments(appointments, num_appointments);

  return 0;
}