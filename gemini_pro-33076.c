//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_PHONE_LEN 16
#define MAX_ENTRIES 100

struct entry {
  char name[MAX_NAME_LEN];
  char phone[MAX_PHONE_LEN];
};

struct phonebook {
  struct entry entries[MAX_ENTRIES];
  int num_entries;
};

void add_entry(struct phonebook *pb, char *name, char *phone) {
  if (pb->num_entries == MAX_ENTRIES) {
    printf("Phonebook is full!\n");
    return;
  }
  strcpy(pb->entries[pb->num_entries].name, name);
  strcpy(pb->entries[pb->num_entries].phone, phone);
  pb->num_entries++;
}

void print_entry(struct entry *e) {
  printf("%s: %s\n", e->name, e->phone);
}

void print_phonebook(struct phonebook *pb) {
  for (int i = 0; i < pb->num_entries; i++) {
    print_entry(&pb->entries[i]);
  }
}

int main() {
  struct phonebook pb;
  pb.num_entries = 0;

  add_entry(&pb, "John Doe", "555-1212");
  add_entry(&pb, "Jane Smith", "555-1213");
  add_entry(&pb, "Bill Jones", "555-1214");

  print_phonebook(&pb);

  return 0;
}