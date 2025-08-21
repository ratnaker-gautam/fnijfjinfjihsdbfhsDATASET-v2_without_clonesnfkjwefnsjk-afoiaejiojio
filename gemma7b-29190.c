//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_Appointments 10

typedef struct Appointment {
  char name[50];
  char time[50];
  struct Appointment* next;
} Appointment;

int main() {
  Appointment* head = NULL;
  int numAppointments = 0;

  // Menu loop
  while (1) {
    int choice;

    printf("Enter 1 to make an appointment, 2 to view appointments, or 3 to exit: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        makeAppointment(&head, &numAppointments);
        break;
      case 2:
        viewAppointments(head);
        break;
      case 3:
        exit(0);
    }
  }

  return 0;
}

void makeAppointment(Appointment** head, int* numAppointments) {
  // Allocate memory for new appointment
  Appointment* newAppointment = (Appointment*)malloc(sizeof(Appointment));

  // Get the appointment details
  printf("Enter your name: ");
  scanf("%s", newAppointment->name);

  printf("Enter the time of your appointment: ");
  scanf("%s", newAppointment->time);

  // Add the new appointment to the list
  newAppointment->next = *head;
  *head = newAppointment;

  // Increment the number of appointments
  (*numAppointments)++;
}

void viewAppointments(Appointment* head) {
  // Traverse the list of appointments
  while (head) {
    printf("Name: %s\n", head->name);
    printf("Time: %s\n", head->time);
    printf("\n");
    head = head->next;
  }
}