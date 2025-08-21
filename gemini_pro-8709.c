//GEMINI-pro DATASET v1.0 Category: Educational ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Welcome message
void welcome() {
  printf("Greetings, intrepid coder!\n\n");
  printf("Welcome to the realm of C, where imagination takes flight!\n");
  printf("Prepare yourself for a journey of discovery and delight!\n\n");
}

// Array manipulation wizardry
void array_magic() {
  int numbers[5] = {1, 2, 3, 4, 5};

  // Show off the original array
  printf("Behold, the original array: ");
  for (int i = 0; i < 5; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n\n");

  // Alter the array elements with a touch of whimsy
  for (int i = 0; i < 5; i++) {
    numbers[i] *= numbers[i];
  }

  // Display the transformed array
  printf("Ta-da! The array after our enchanting transformation: ");
  for (int i = 0; i < 5; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n\n");
}

// Pointers? They're a blast!
void pointer_play() {
  int a = 5;
  int *ptr = &a;

  // Introduce the duo
  printf("Meet our star, the integer 'a': %d\n", a);
  printf("And its loyal companion, the pointer 'ptr': %p\n", ptr);

  // Showcase how they interact
  *ptr = 10;
  printf("\nWith a flick of the pointer, 'a' has become: %d\n", a);

  // Let's not forget the address
  printf("\nAnd here's the secret lair of 'a', accessed through 'ptr': %p\n", &a);
}

// Structures: Building blocks of wonder
void structural_splendor() {
  struct Person {
    char name[50];
    int age;
    char favorite_color[20];
  };

  // Create a captivating character
  struct Person hero = {"Anya", 25, "Emerald"};

  // Introduce the extraordinary hero
  printf("\nAllow me to present Anya, a radiant being with a heart full of dreams:\n");
  printf("Name: %s\nAge: %d\nFavorite Color: %s\n", hero.name, hero.age, hero.favorite_color);
}

// Farewell, dear adventurer
void farewell() {
  printf("\n\nMy journey with you has been an adventure I shall cherish.\n");
  printf("May your future codes be filled with brilliance and joy!\n");
  printf("Farewell, fellow explorer, and keep exploring the wonders of programming!\n");
}

int main() {
  welcome();
  array_magic();
  pointer_play();
  structural_splendor();
  farewell();
  return 0;
}