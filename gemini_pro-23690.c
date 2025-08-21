//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: excited
// Welcome to our ecstatic Appointment Scheduler! Get ready for the most exhilarating way to organize your busy life!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Let's define our ecstatic data structures!
typedef struct Appointment {
  char title[50];
  char description[100];
  int day;
  int month;
  int year;
  int hour;
  int minute;
} Appointment;

typedef struct AppointmentList {
  Appointment appointments[100];
  int count;
} AppointmentList;

// Prepare yourself for some exhilarating functions!
void addAppointment(AppointmentList *list, Appointment appointment) {
  if (list->count < 100) {
    list->appointments[list->count++] = appointment;
    printf("Yahoo! Appointment successfully added. Time to celebrate!\n");
  } else {
    printf("Oops! Looks like your schedule is bursting with excitement. No more appointments for today!\n");
  }
}

void printAppointment(Appointment appointment) {
  printf("Get ready for some serious excitement!\n");
  printf("Title: %s\n", appointment.title);
  printf("Description: %s\n", appointment.description);
  printf("Date: %d/%d/%d\n", appointment.day, appointment.month, appointment.year);
  printf("Time: %d:%d\n", appointment.hour, appointment.minute);
  printf("Prepare to be thrilled!\n");
}

void printAppointmentList(AppointmentList *list) {
  printf("Hold on tight for the ultimate appointment extravaganza!\n");
  for (int i = 0; i < list->count; i++) {
    printAppointment(list->appointments[i]);
  }
  printf("Whew! That's a lot of excitement in one place!\n");
}

int main(void) {
  // Let's rock and roll with an ecstatic appointment list!
  AppointmentList list;
  list.count = 0;

  // Buckle up for some thrilling appointment additions!
  Appointment appointment1 = {
    .title = "Cosmic Dance Party",
    .description = "Get ready for some intergalactic grooves!",
    .day = 15,
    .month = 7,
    .year = 2023,
    .hour = 19,
    .minute = 30
  };
  addAppointment(&list, appointment1);

  Appointment appointment2 = {
    .title = "Mind-Blowing Meditation",
    .description = "Prepare for a transcendental journey!",
    .day = 22,
    .month = 8,
    .year = 2023,
    .hour = 10,
    .minute = 0
  };
  addAppointment(&list, appointment2);

  // Time to witness the grand finale - printing the list of ecstatic appointments!
  printAppointmentList(&list);

  return 0;
}