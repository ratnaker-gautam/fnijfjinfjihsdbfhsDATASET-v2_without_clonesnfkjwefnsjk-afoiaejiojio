//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: lively
// Hey there, party people! 🎉 Let's make a phone book! 📞

// First, we need to define our struct to store the phone numbers and names
struct phone_book {
  char name[20];
  char number[10];
};

// Now, let's create an array to store all our phone book entries
struct phone_book entries[10];

// Next, we'll define some functions to play around with our phone book
void add_entry(char *name, char *number);
void remove_entry(char *name);
void print_all_entries();

// And finally, we'll start adding some entries to our phone book! 📝

int main() {
  // Let's add some entries, shall we? 🤔
  add_entry("John Doe", "555-1234");
  add_entry("Jane Doe", "555-5678");
  add_entry("Bob Smith", "555-9012");

  // Oops, I think we need to remove one of those entries now! 😅
  remove_entry("Jane Doe");

  // Okay, now that we've had our fun, let's print out all our remaining entries! 📣
  print_all_entries();

  return 0;
}

// Here are our function definitions! 🔨
void add_entry(char *name, char *number) {
  int i;
  for (i = 0; i < 10; i++) {
    if (strcmp(entries[i].name, "") == 0) {
      strcpy(entries[i].name, name);
      strcpy(entries[i].number, number);
      break;
    }
  }
  if (i == 10) {
    printf("Phone book is full! 😢\n");
  }
}

void remove_entry(char *name) {
  int i;
  for (i = 0; i < 10; i++) {
    if (strcmp(entries[i].name, name) == 0) {
      memset(entries[i].name, 0, 20);
      memset(entries[i].number, 0, 10);
      break;
    }
  }
}

void print_all_entries() {
  int i;
  for (i = 0; i < 10; i++) {
    if (entries[i].name[0] != '\0') {
      printf("%s: %s\n", entries[i].name, entries[i].number);
    }
  }
}