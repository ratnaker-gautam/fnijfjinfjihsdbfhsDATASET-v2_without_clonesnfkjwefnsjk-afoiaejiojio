//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the Romeo and Juliet structures
struct Romeo {
  char name[20];
  int age;
  char message[100];
};

struct Juliet {
  char name[20];
  int age;
  char message[100];
};

// Create an array of Romeo and Juliet structures
struct Romeo romeo[10];
struct Juliet juliet[10];

// Initialize the Romeo and Juliet structures
void initialize() {
  // Romeo
  strcpy(romeo[0].name, "Romeo");
  romeo[0].age = 16;
  strcpy(romeo[0].message, "But soft! what light through yonder window breaks?");

  strcpy(romeo[1].name, "Romeo");
  romeo[1].age = 17;
  strcpy(romeo[1].message, "It is the east, and Juliet is the sun.");

  strcpy(romeo[2].name, "Romeo");
  romeo[2].age = 18;
  strcpy(romeo[2].message, "Arise, fair sun, and kill the envious moon.");

  // Juliet
  strcpy(juliet[0].name, "Juliet");
  juliet[0].age = 13;
  strcpy(juliet[0].message, "O Romeo, Romeo! wherefore art thou Romeo?");

  strcpy(juliet[1].name, "Juliet");
  juliet[1].age = 14;
  strcpy(juliet[1].message, "Deny thy father and refuse thy name.");

  strcpy(juliet[2].name, "Juliet");
  juliet[2].age = 15;
  strcpy(juliet[2].message, "Or, if thou wilt not, be but sworn my love.");
}

// Print the Romeo and Juliet structures
void print() {
  // Romeo
  for (int i = 0; i < 3; i++) {
    printf("%s (%d): %s\n", romeo[i].name, romeo[i].age, romeo[i].message);
  }

  // Juliet
  for (int i = 0; i < 3; i++) {
    printf("%s (%d): %s\n", juliet[i].name, juliet[i].age, juliet[i].message);
  }
}

// Main function
int main() {
  // Initialize the Romeo and Juliet structures
  initialize();

  // Print the Romeo and Juliet structures
  print();

  return 0;
}