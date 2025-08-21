//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: automated
#include <stdio.h>
#include <string.h>

#define MAX_APPOINTMENTS 10

typedef struct Appointment {
  char name[50];
  char date[20];
  char time[20];
  int id;
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];

void scheduleAppointment(char *name, char *date, char *time) {
  int i = 0;
  for (i = 0; i < MAX_APPOINTMENTS; i++) {
    if (appointments[i].id == -1) {
      appointments[i].id = i;
      strcpy(appointments[i].name, name);
      strcpy(appointments[i].date, date);
      strcpy(appointments[i].time, time);
      return;
    }
  }

  printf("Error: No available appointments.\n");
}

int main() {
  int i = 0;
  for (i = 0; i < MAX_APPOINTMENTS; i++) {
    appointments[i].id = -1;
  }

  scheduleAppointment("John Doe", "2023-08-01", "10:00");
  scheduleAppointment("Jane Doe", "2023-08-02", "12:00");

  for (i = 0; i < MAX_APPOINTMENTS; i++) {
    if (appointments[i].id != -1) {
      printf("Name: %s\n", appointments[i].name);
      printf("Date: %s\n", appointments[i].date);
      printf("Time: %s\n", appointments[i].time);
      printf("ID: %d\n", appointments[i].id);
      printf("\n");
    }
  }

  return 0;
}