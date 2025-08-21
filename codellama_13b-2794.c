//Code Llama-13B DATASET v1.0 Category: System administration ; Style: romantic
// Romantic System Administration Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to get user input
void get_input(char *input, int size) {
  fgets(input, size, stdin);
  input[strcspn(input, "\n")] = '\0';
}

// Function to print a message
void print_message(char *message) {
  printf("%s", message);
}

// Function to get the user's name
void get_name() {
  char name[20];
  print_message("What is your name? ");
  get_input(name, 20);
  printf("Hello, %s! How are you today?\n", name);
}

// Function to get the user's favorite food
void get_favorite_food() {
  char food[20];
  print_message("What is your favorite food? ");
  get_input(food, 20);
  printf("I love %s too! It's my favorite too!\n", food);
}

// Function to get the user's favorite movie
void get_favorite_movie() {
  char movie[20];
  print_message("What is your favorite movie? ");
  get_input(movie, 20);
  printf("I've always wanted to watch %s! It's a classic!\n", movie);
}

// Function to get the user's favorite music
void get_favorite_music() {
  char music[20];
  print_message("What is your favorite music? ");
  get_input(music, 20);
  printf("I love listening to %s! It's so relaxing.\n", music);
}

// Main function
int main() {
  get_name();
  get_favorite_food();
  get_favorite_movie();
  get_favorite_music();
  return 0;
}