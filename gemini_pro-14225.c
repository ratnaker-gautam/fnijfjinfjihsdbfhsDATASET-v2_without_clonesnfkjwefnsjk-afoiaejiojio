//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct appointment {
  char name[50];
  char date[20];
  char time[20];
  int duration;
} appointment_t;

// Define the array of appointments
appointment_t appointments[MAX_APPOINTMENTS];

// Define the number of appointments
int num_appointments = 0;

// Function to add an appointment
void add_appointment(char *name, char *date, char *time, int duration) {
  // Check if the array of appointments is full
  if (num_appointments == MAX_APPOINTMENTS) {
    printf("The array of appointments is full.\n");
    return;
  }

  // Copy the appointment data into the array
  strcpy(appointments[num_appointments].name, name);
  strcpy(appointments[num_appointments].date, date);
  strcpy(appointments[num_appointments].time, time);
  appointments[num_appointments].duration = duration;

  // Increment the number of appointments
  num_appointments++;
}

// Function to print the appointments
void print_appointments() {
  // Loop through the array of appointments
  for (int i = 0; i < num_appointments; i++) {
    // Print the appointment data
    printf("%s %s %s %d\n", appointments[i].name, appointments[i].date, appointments[i].time, appointments[i].duration);
  }
}

// Function to search for an appointment
int search_appointment(char *name) {
  // Loop through the array of appointments
  for (int i = 0; i < num_appointments; i++) {
    // Check if the appointment name matches the search string
    if (strcmp(appointments[i].name, name) == 0) {
      // Return the index of the appointment
      return i;
    }
  }

  // Return -1 if the appointment was not found
  return -1;
}

// Function to delete an appointment
void delete_appointment(char *name) {
  // Search for the appointment
  int index = search_appointment(name);

  // Check if the appointment was found
  if (index == -1) {
    printf("The appointment was not found.\n");
    return;
  }

  // Shift the appointments after the deleted appointment to the left
  for (int i = index + 1; i < num_appointments; i++) {
    appointments[i - 1] = appointments[i];
  }

  // Decrement the number of appointments
  num_appointments--;
}

// Main function
int main() {
  // Add some appointments
  add_appointment("John Doe", "2023-03-08", "10:00", 60);
  add_appointment("Jane Doe", "2023-03-09", "11:00", 30);
  add_appointment("John Smith", "2023-03-10", "12:00", 45);

  // Print the appointments
  printf("Appointments:\n");
  print_appointments();

  // Search for an appointment
  char *name = "John Doe";
  int index = search_appointment(name);

  // Check if the appointment was found
  if (index == -1) {
    printf("The appointment was not found.\n");
  } else {
    printf("The appointment was found at index %d.\n", index);
  }

  // Delete the appointment
  delete_appointment(name);

  // Print the appointments
  printf("Appointments after deletion:\n");
  print_appointments();

  return 0;
}