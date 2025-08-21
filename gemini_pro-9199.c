//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATS 100
#define MAX_CAT_NAME_LENGTH 20
#define MAX_CAT_DESCRIPTION_LENGTH 100

// Define the cat struct
typedef struct cat {
  char cat_name[MAX_CAT_NAME_LENGTH];
  char cat_description[MAX_CAT_DESCRIPTION_LENGTH];
} cat;

// Define the cat array
cat cats[MAX_CATS];

// Define the function to add a cat to the array
void add_cat(char cat_name[], char cat_description[]) {
  // Find the first empty slot in the array
  int i;
  for (i = 0; i < MAX_CATS; i++) {
    if (strlen(cats[i].cat_name) == 0) {
      break;
    }
  }

  // If there is no empty slot, return
  if (i == MAX_CATS) {
    return;
  }

  // Copy the cat's name and description into the array
  strcpy(cats[i].cat_name, cat_name);
  strcpy(cats[i].cat_description, cat_description);
}

// Define the function to print the cats in the array
void print_cats() {
  // Iterate over the array and print each cat's name and description
  int i;
  for (i = 0; i < MAX_CATS; i++) {
    if (strlen(cats[i].cat_name) == 0) {
      break;
    }
    printf("%s: %s\n", cats[i].cat_name, cats[i].cat_description);
  }
}

// Define the main function
int main() {
  // Add some cats to the array
  add_cat("Whiskers", "A friendly ginger cat with white paws.");
  add_cat("Mittens", "A shy black cat with green eyes.");
  add_cat("Fluffy", "A playful white cat with blue eyes.");

  // Print the cats in the array
  print_cats();

  return 0;
}