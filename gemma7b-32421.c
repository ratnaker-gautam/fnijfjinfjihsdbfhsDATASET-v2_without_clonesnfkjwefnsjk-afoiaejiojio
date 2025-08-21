//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Appointments 10
#define MAX_NAME_LENGTH 20

typedef struct Appointment {
  char name[MAX_NAME_LENGTH];
  char date[MAX_NAME_LENGTH];
  char time[MAX_NAME_LENGTH];
  struct Appointment* next;
} Appointment;

void addAppointment(Appointment** head) {
  Appointment* newAppointment = (Appointment*)malloc(sizeof(Appointment));
  newAppointment->next = NULL;

  printf("Enter your name: ");
  scanf("%s", newAppointment->name);

  printf("Enter the date: ");
  scanf("%s", newAppointment->date);

  printf("Enter the time: ");
  scanf("%s", newAppointment->time);

  if (*head == NULL) {
    *head = newAppointment;
  } else {
    (*head)->next = newAppointment;
  }
}

void printAppointments(Appointment* head) {
  while (head) {
    printf("Name: %s\n", head->name);
    printf("Date: %s\n", head->date);
    printf("Time: %s\n", head->time);
    printf("\n");
    head = head->next;
  }
}

int main() {
  Appointment* head = NULL;

  while (1) {
    printf("Enter 1 to add an appointment, 2 to print appointments, or 3 to exit: ");
    int choice = scanf("%d");

    switch (choice) {
      case 1:
        addAppointment(&head);
        break;
      case 2:
        printAppointments(head);
        break;
      case 3:
        exit(0);
    }
  }

  return 0;
}