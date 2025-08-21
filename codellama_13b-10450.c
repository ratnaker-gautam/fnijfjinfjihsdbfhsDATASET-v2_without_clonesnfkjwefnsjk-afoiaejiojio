//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int day;
  int month;
  int year;
} Date;

typedef struct {
  int start_hour;
  int start_minute;
  int end_hour;
  int end_minute;
} Time;

typedef struct {
  Date date;
  Time time;
} Appointment;

void print_appointment(Appointment appointment) {
  printf("Appointment on %d/%d/%d at %d:%d - %d:%d\n",
         appointment.date.day,
         appointment.date.month,
         appointment.date.year,
         appointment.time.start_hour,
         appointment.time.start_minute,
         appointment.time.end_hour,
         appointment.time.end_minute);
}

int main() {
  Appointment appointment = {
    .date = {
      .day = 1,
      .month = 2,
      .year = 2023
    },
    .time = {
      .start_hour = 10,
      .start_minute = 0,
      .end_hour = 12,
      .end_minute = 0
    }
  };

  print_appointment(appointment);

  return 0;
}