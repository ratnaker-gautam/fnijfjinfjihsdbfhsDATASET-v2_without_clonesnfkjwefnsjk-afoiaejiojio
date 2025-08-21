//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_APPOINTMENTS 100

typedef struct Appointment {
  char name[50];
  char description[100];
  int day;
  int month;
  int year;
  int hour;
  int minute;
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_appointment(char *name, char *description, int day, int month, int year, int hour, int minute) {
  if (num_appointments >= MAX_APPOINTMENTS) {
    printf("Error: Too many appointments.\n");
    return;
  }

  strcpy(appointments[num_appointments].name, name);
  strcpy(appointments[num_appointments].description, description);
  appointments[num_appointments].day = day;
  appointments[num_appointments].month = month;
  appointments[num_appointments].year = year;
  appointments[num_appointments].hour = hour;
  appointments[num_appointments].minute = minute;

  num_appointments++;
}

void print_appointments() {
  for (int i = 0; i < num_appointments; i++) {
    printf("%s\n", appointments[i].name);
    printf("%s\n", appointments[i].description);
    printf("%d/%d/%d %d:%d\n", appointments[i].day, appointments[i].month, appointments[i].year, appointments[i].hour, appointments[i].minute);
    printf("\n");
  }
}

int main() {
  add_appointment("John Doe", "Meeting", 1, 1, 2023, 10, 0);
  add_appointment("Jane Doe", "Lunch", 2, 1, 2023, 12, 0);
  add_appointment("Mary Smith", "Appointment", 1, 2, 2023, 10, 0);

  print_appointments();

  return 0;
}