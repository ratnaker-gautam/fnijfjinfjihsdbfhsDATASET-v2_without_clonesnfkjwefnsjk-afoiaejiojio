//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: single-threaded
// phonebook.c
#include <stdio.h>
#include <string.h>

#define MAX_PHONES 10

// Phonebook entry
typedef struct {
  char name[20];
  char phone[15];
} entry_t;

// Phonebook
entry_t phonebook[MAX_PHONES];

// Add entry to phonebook
void add_entry(char *name, char *phone) {
  for (int i = 0; i < MAX_PHONES; i++) {
    if (strcmp(phonebook[i].name, "") == 0) {
      strcpy(phonebook[i].name, name);
      strcpy(phonebook[i].phone, phone);
      return;
    }
  }
  printf("Phonebook is full.");
}

// Lookup phone number by name
char *lookup_phone(char *name) {
  for (int i = 0; i < MAX_PHONES; i++) {
    if (strcmp(phonebook[i].name, name) == 0) {
      return phonebook[i].phone;
    }
  }
  return NULL;
}

// Remove entry from phonebook
void remove_entry(char *name) {
  for (int i = 0; i < MAX_PHONES; i++) {
    if (strcmp(phonebook[i].name, name) == 0) {
      phonebook[i].name[0] = '\0';
      phonebook[i].phone[0] = '\0';
      return;
    }
  }
  printf("Entry not found.");
}

// Print phonebook
void print_phonebook() {
  for (int i = 0; i < MAX_PHONES; i++) {
    if (strcmp(phonebook[i].name, "") != 0) {
      printf("%s: %s\n", phonebook[i].name, phonebook[i].phone);
    }
  }
}

int main() {
  // Add entries to phonebook
  add_entry("John", "555-1234");
  add_entry("Jane", "555-5678");
  add_entry("Bob", "555-9012");

  // Lookup phone number by name
  char *phone = lookup_phone("John");
  printf("Phone number for John: %s\n", phone);

  // Remove entry from phonebook
  remove_entry("Bob");

  // Print phonebook
  print_phonebook();

  return 0;
}