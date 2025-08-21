//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 10
#define MAX_APPOINTMENTS 100

// User structure
typedef struct {
  char username[20];
  char password[20];
  int num_appointments;
  struct appointment *appointments[MAX_APPOINTMENTS];
} user;

// Appointment structure
typedef struct {
  char title[50];
  char description[200];
  time_t start_time;
  time_t end_time;
} appointment;

// Global variables
user users[MAX_USERS];
int num_users = 0;
appointment appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

// Function to create a new user
void create_user(char *username, char *password) {
  // Check if the username is already taken
  for (int i = 0; i < num_users; i++) {
    if (strcmp(users[i].username, username) == 0) {
      printf("Error: Username already taken\n");
      return;
    }
  }

  // Create the new user
  strcpy(users[num_users].username, username);
  strcpy(users[num_users].password, password);
  users[num_users].num_appointments = 0;
  num_users++;
}

// Function to login a user
int login_user(char *username, char *password) {
  // Find the user
  for (int i = 0; i < num_users; i++) {
    if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
      return i;
    }
  }

  // User not found
  return -1;
}

// Function to create a new appointment
void create_appointment(int user_index, char *title, char *description, time_t start_time, time_t end_time) {
  // Check if the user has reached the maximum number of appointments
  if (users[user_index].num_appointments >= MAX_APPOINTMENTS) {
    printf("Error: User has reached the maximum number of appointments\n");
    return;
  }

  // Create the new appointment
  strcpy(appointments[num_appointments].title, title);
  strcpy(appointments[num_appointments].description, description);
  appointments[num_appointments].start_time = start_time;
  appointments[num_appointments].end_time = end_time;

  // Add the appointment to the user's list of appointments
  users[user_index].appointments[users[user_index].num_appointments] = &appointments[num_appointments];
  users[user_index].num_appointments++;

  num_appointments++;
}

// Function to cancel an appointment
void cancel_appointment(int user_index, int appointment_index) {
  // Check if the appointment is valid
  if (appointment_index < 0 || appointment_index >= users[user_index].num_appointments) {
    printf("Error: Invalid appointment index\n");
    return;
  }

  // Remove the appointment from the user's list of appointments
  for (int i = appointment_index + 1; i < users[user_index].num_appointments; i++) {
    users[user_index].appointments[i - 1] = users[user_index].appointments[i];
  }
  users[user_index].num_appointments--;

  // Remove the appointment from the global list of appointments
  for (int i = appointment_index + 1; i < num_appointments; i++) {
    appointments[i - 1] = appointments[i];
  }
  num_appointments--;
}

// Function to print a list of appointments
void print_appointments(int user_index) {
  // Print the user's username
  printf("Appointments for %s:\n", users[user_index].username);

  // Print the list of appointments
  for (int i = 0; i < users[user_index].num_appointments; i++) {
    printf("  %s (%s - %s)\n", appointments[i].title, ctime(&appointments[i].start_time), ctime(&appointments[i].end_time));
  }
}

// Main function
int main() {
  // Create some sample users
  create_user("alice", "password1");
  create_user("bob", "password2");
  create_user("eve", "password3");

  // Create some sample appointments
  create_appointment(0, "Meeting with John", "Discuss the project deadline", time(NULL) + 3600, time(NULL) + 4200);
  create_appointment(1, "Lunch with Mary", "Catch up and talk about the new project", time(NULL) + 7200, time(NULL) + 8400);
  create_appointment(2, "Doctor's appointment", "Annual checkup", time(NULL) + 10800, time(NULL) + 12000);

  // Login a user
  int user_index = login_user("alice", "password1");
  if (user_index == -1) {
    printf("Error: Invalid username or password\n");
    return 1;
  }

  // Print the user's appointments
  print_appointments(user_index);

  return 0;
}