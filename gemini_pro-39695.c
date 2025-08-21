//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of appointments
#define MAX_APPOINTMENTS 100

// Define the structure of an appointment
typedef struct {
  char name[50];
  char date[20];
  char time[20];
} Appointment;

// Define the array of appointments
Appointment appointments[MAX_APPOINTMENTS];

// Define the current number of appointments
int numAppointments = 0;

// Function to add an appointment
void addAppointment(char *name, char *date, char *time) {
  // Check if the array of appointments is full
  if (numAppointments >= MAX_APPOINTMENTS) {
    printf("Error: The array of appointments is full.\n");
    return;
  }

  // Copy the appointment data into the array
  strcpy(appointments[numAppointments].name, name);
  strcpy(appointments[numAppointments].date, date);
  strcpy(appointments[numAppointments].time, time);

  // Increment the number of appointments
  numAppointments++;
}

// Function to print the appointments
void printAppointments() {
  // Loop through the array of appointments
  for (int i = 0; i < numAppointments; i++) {
    // Print the appointment data
    printf("%s - %s - %s\n", appointments[i].name, appointments[i].date, appointments[i].time);
  }
}

// Function to search for an appointment by name
int searchAppointmentByName(char *name) {
  // Loop through the array of appointments
  for (int i = 0; i < numAppointments; i++) {
    // Check if the appointment name matches the search name
    if (strcmp(appointments[i].name, name) == 0) {
      // Return the index of the appointment
      return i;
    }
  }

  // Return -1 if the appointment is not found
  return -1;
}

// Function to delete an appointment by name
void deleteAppointmentByName(char *name) {
  // Search for the appointment by name
  int index = searchAppointmentByName(name);

  // Check if the appointment was found
  if (index == -1) {
    printf("Error: The appointment was not found.\n");
    return;
  }

  // Shift the appointments after the deleted appointment to the left
  for (int i = index; i < numAppointments - 1; i++) {
    appointments[i] = appointments[i + 1];
  }

  // Decrement the number of appointments
  numAppointments--;
}

// Function to sort the appointments by name
void sortAppointmentsByName() {
  // Use the bubble sort algorithm to sort the appointments by name
  for (int i = 0; i < numAppointments - 1; i++) {
    for (int j = 0; j < numAppointments - i - 1; j++) {
      if (strcmp(appointments[j].name, appointments[j + 1].name) > 0) {
        // Swap the appointments
        Appointment temp = appointments[j];
        appointments[j] = appointments[j + 1];
        appointments[j + 1] = temp;
      }
    }
  }
}

// Main function
int main() {
  // Add some appointments to the array
  addAppointment("John Doe", "2023-03-08", "10:00 AM");
  addAppointment("Jane Doe", "2023-03-10", "11:00 AM");
  addAppointment("John Smith", "2023-03-12", "12:00 PM");

  // Print the appointments
  printf("Appointments:\n");
  printAppointments();

  // Search for an appointment by name
  char *name = "John Doe";
  int index = searchAppointmentByName(name);

  // Check if the appointment was found
  if (index == -1) {
    printf("Error: The appointment was not found.\n");
  } else {
    printf("Appointment found:\n");
    // Print the appointment data
    printf("%s - %s - %s\n", appointments[index].name, appointments[index].date, appointments[index].time);
  }

  // Delete the appointment by name
  deleteAppointmentByName(name);

  // Print the appointments
  printf("Appointments after deleting:\n");
  printAppointments();

  // Sort the appointments by name
  sortAppointmentsByName();

  // Print the sorted appointments
  printf("Appointments after sorting:\n");
  printAppointments();

  return 0;
}