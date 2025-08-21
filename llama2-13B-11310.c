//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_AGE 100

// Declare some fun variables
char* name = "Anonymous";
int age = 0;

// Function to ask for user's name and age
void get_user_info() {
  printf("Welcome to the party! Please tell me your name and age:\n");
  scanf("%255s%d", name, &age);
  if (age < 0 || age > MAX_AGE) {
    printf("Oh no! Age must be between 1 and %d. Try again!\n", MAX_AGE);
    get_user_info();
  }
}

// Function to print out a fun message
void print_message() {
  time_t now = time(NULL);
  struct tm *time_info = localtime(&now);
  char *message = "Happy birthday, ";
  message = message + strlen(message);
  message[0] = '(';
  message[1] = ' ';
  message[2] = 'A';
  message[3] = 'l';
  message[4] = 'l';
  message[5] = 'c';
  message[6] = 'o';
  message[7] = 'm';
  message[8] = 'e';
  message[9] = '!';
  message[10] = '\0';
  printf(message, time_info->tm_mday, time_info->tm_mon + 1);
}

int main() {
  srand(time(NULL));

  // Ask for user's name and age
  get_user_info();

  // Print out a fun message
  print_message();

  // Do some random stuff
  int random_number = rand() % 10;
  if (random_number == 0) {
    printf("Happy birthday again! :D\n");
  } else if (random_number == 1) {
    printf("You're a party animal! :P\n");
  } else {
    printf("You're so random! :O\n");
  }

  return 0;
}