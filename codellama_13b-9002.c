//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: multiplayer
/*
 * A unique C Phone Book example program in a multiplayer style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_NUMBER_LENGTH 20
#define MAX_PHONEBOOK_SIZE 100

typedef struct {
  char name[MAX_NAME_LENGTH];
  char number[MAX_NUMBER_LENGTH];
} PhoneBookEntry;

void print_phonebook(PhoneBookEntry phonebook[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%s: %s\n", phonebook[i].name, phonebook[i].number);
  }
}

void add_entry(PhoneBookEntry phonebook[], int size, char* name, char* number) {
  if (size < MAX_PHONEBOOK_SIZE) {
    PhoneBookEntry entry;
    strcpy(entry.name, name);
    strcpy(entry.number, number);
    phonebook[size] = entry;
  }
}

void remove_entry(PhoneBookEntry phonebook[], int size, char* name) {
  for (int i = 0; i < size; i++) {
    if (strcmp(phonebook[i].name, name) == 0) {
      for (int j = i; j < size - 1; j++) {
        phonebook[j] = phonebook[j + 1];
      }
      break;
    }
  }
}

int main() {
  PhoneBookEntry phonebook[MAX_PHONEBOOK_SIZE];
  int size = 0;

  // Add some initial entries
  add_entry(phonebook, size, "John", "123-456-7890");
  add_entry(phonebook, size, "Jane", "234-567-8901");
  add_entry(phonebook, size, "Jim", "345-678-9012");
  size += 3;

  // Print the phonebook
  print_phonebook(phonebook, size);

  // Remove an entry
  remove_entry(phonebook, size, "Jim");
  size--;

  // Print the updated phonebook
  print_phonebook(phonebook, size);

  return 0;
}