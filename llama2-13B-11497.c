//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_NAME_LENGTH 50

// Global variables
const char *NAME = "My Love";
const char *ADDR = "123 Main St";
const char *PHONE = "555-1234";

int main() {
  // Declare variables
  char name[MAX_NAME_LENGTH];
  char address[MAX_LINE_LENGTH];
  char phone[MAX_LINE_LENGTH];
  int age;

  // Ask for user input
  printf("What is your name? ");
  fgets(name, MAX_NAME_LENGTH, stdin);
  printf("What is your address? ");
  fgets(address, MAX_LINE_LENGTH, stdin);
  printf("What is your phone number? ");
  fgets(phone, MAX_LINE_LENGTH, stdin);

  // Validate user input
  if (strlen(name) > MAX_NAME_LENGTH) {
    printf("Error: Name too long\n");
    return 1;
  }

  if (strlen(address) > MAX_LINE_LENGTH) {
    printf("Error: Address too long\n");
    return 1;
  }

  if (strlen(phone) > MAX_LINE_LENGTH) {
    printf("Error: Phone number too long\n");
    return 1;
  }

  // Print love message
  printf("My dearest %s, I love you more than words can say. You are the sunshine to my sky and the moonlight to my night. You are the reason I wake up every morning with a smile on my face and the reason I fall asleep with a heart full of joy. I love you, my sweet %s, with all my heart and soul. Forever and always, your %s\n", name, name, NAME);

  // Print address and phone number
  printf("P.S. You can reach me at %s or call me at %s\n", address, phone);

  return 0;
}