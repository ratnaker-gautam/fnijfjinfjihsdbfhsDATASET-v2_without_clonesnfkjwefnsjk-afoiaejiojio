//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: random
/*
 * A unique C Appointment Scheduler example program
 *
 * This program allows users to schedule appointments for a specific date and time.
 * It also allows users to view their scheduled appointments, cancel appointments, and
 * view a list of all upcoming appointments.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store appointment information
typedef struct {
  char date[11];
  char time[9];
  char name[31];
  char contact[11];
} Appointment;

// Function to add a new appointment
void addAppointment(Appointment *appointments, int *size) {
  printf("Enter appointment date (DD/MM/YYYY): ");
  scanf("%10s", appointments[*size].date);
  printf("Enter appointment time (HH:MM): ");
  scanf("%8s", appointments[*size].time);
  printf("Enter appointment name: ");
  scanf("%30s", appointments[*size].name);
  printf("Enter appointment contact: ");
  scanf("%10s", appointments[*size].contact);
  *size += 1;
}

// Function to view all appointments
void viewAppointments(Appointment *appointments, int size) {
  printf("Upcoming appointments:\n");
  for (int i = 0; i < size; i++) {
    printf("%d. %s %s %s %s\n", i + 1, appointments[i].date, appointments[i].time, appointments[i].name, appointments[i].contact);
  }
}

// Function to cancel an appointment
void cancelAppointment(Appointment *appointments, int size, int index) {
  if (index < size) {
    appointments[index].date[0] = '\0';
    appointments[index].time[0] = '\0';
    appointments[index].name[0] = '\0';
    appointments[index].contact[0] = '\0';
  } else {
    printf("Invalid appointment index.\n");
  }
}

// Function to view a specific appointment
void viewAppointment(Appointment *appointments, int size, int index) {
  if (index < size) {
    printf("%s %s %s %s\n", appointments[index].date, appointments[index].time, appointments[index].name, appointments[index].contact);
  } else {
    printf("Invalid appointment index.\n");
  }
}

int main() {
  // Initialize appointment structure
  Appointment appointments[100];
  int size = 0;

  // Add appointments
  addAppointment(appointments, &size);
  addAppointment(appointments, &size);

  // View appointments
  viewAppointments(appointments, size);

  // Cancel an appointment
  cancelAppointment(appointments, size, 1);

  // View appointments
  viewAppointments(appointments, size);

  // View a specific appointment
  viewAppointment(appointments, size, 1);

  return 0;
}