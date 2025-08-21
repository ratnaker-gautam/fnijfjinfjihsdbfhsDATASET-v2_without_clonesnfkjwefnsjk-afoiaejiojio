//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: excited
/*
 * Unique C Appointment Scheduler Example Program
 *
 * This program allows users to schedule appointments for a specific date and time.
 * It includes features such as adding, editing, and deleting appointments, as well as
 * displaying a list of all appointments for a given date.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

// Structure to represent an appointment
struct appointment {
  char date[11];
  char time[6];
  char name[51];
};

// Function to add a new appointment
void add_appointment(struct appointment *appointments, int *num_appointments) {
  // Prompt user for appointment details
  printf("Enter date (MM/DD/YYYY): ");
  scanf("%10s", appointments[*num_appointments].date);
  printf("Enter time (HH:MM): ");
  scanf("%5s", appointments[*num_appointments].time);
  printf("Enter name: ");
  scanf("%50s", appointments[*num_appointments].name);

  // Increment number of appointments
  (*num_appointments)++;
}

// Function to edit an existing appointment
void edit_appointment(struct appointment *appointments, int *num_appointments) {
  // Prompt user for appointment details
  printf("Enter appointment number: ");
  int appointment_num;
  scanf("%d", &appointment_num);

  // Check if appointment number is valid
  if (appointment_num < 0 || appointment_num >= *num_appointments) {
    printf("Invalid appointment number.\n");
    return;
  }

  printf("Enter new date (MM/DD/YYYY): ");
  scanf("%10s", appointments[appointment_num].date);
  printf("Enter new time (HH:MM): ");
  scanf("%5s", appointments[appointment_num].time);
  printf("Enter new name: ");
  scanf("%50s", appointments[appointment_num].name);
}

// Function to delete an existing appointment
void delete_appointment(struct appointment *appointments, int *num_appointments) {
  // Prompt user for appointment details
  printf("Enter appointment number: ");
  int appointment_num;
  scanf("%d", &appointment_num);

  // Check if appointment number is valid
  if (appointment_num < 0 || appointment_num >= *num_appointments) {
    printf("Invalid appointment number.\n");
    return;
  }

  // Decrement number of appointments
  (*num_appointments)--;

  // Move appointments after the deleted appointment up one index
  for (int i = appointment_num; i < *num_appointments; i++) {
    appointments[i] = appointments[i + 1];
  }
}

// Function to display a list of all appointments for a given date
void display_appointments(struct appointment *appointments, int num_appointments) {
  // Prompt user for date
  printf("Enter date (MM/DD/YYYY): ");
  char date[11];
  scanf("%10s", date);

  // Display appointments for the given date
  for (int i = 0; i < num_appointments; i++) {
    if (strcmp(date, appointments[i].date) == 0) {
      printf("Appointment %d: %s at %s with %s\n", i + 1, appointments[i].date, appointments[i].time, appointments[i].name);
    }
  }
}

int main() {
  // Initialize appointment array and number of appointments
  struct appointment appointments[MAX_APPOINTMENTS];
  int num_appointments = 0;

  // Prompt user for action
  printf("Enter action (add, edit, delete, or display): ");
  char action[10];
  scanf("%9s", action);

  // Execute action
  if (strcmp(action, "add") == 0) {
    add_appointment(appointments, &num_appointments);
  } else if (strcmp(action, "edit") == 0) {
    edit_appointment(appointments, &num_appointments);
  } else if (strcmp(action, "delete") == 0) {
    delete_appointment(appointments, &num_appointments);
  } else if (strcmp(action, "display") == 0) {
    display_appointments(appointments, num_appointments);
  } else {
    printf("Invalid action.\n");
  }

  return 0;
}