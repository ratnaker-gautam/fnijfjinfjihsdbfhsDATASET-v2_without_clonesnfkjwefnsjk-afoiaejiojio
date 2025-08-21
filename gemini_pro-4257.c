//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Romeo and Juliet structures
typedef struct {
  char *name;
  char *quote;
} Romeo;

typedef struct {
  char *name;
  char *quote;
} Juliet;

// Create an array of Romeos
Romeo romeos[] = {
  {"Romeo", "But soft! What light through yonder window breaks?"},
  {"Romeo", "Did my heart love till now? For I ne'er saw true beauty till this night."},
  {"Romeo", "With love's light wings did I o'erperch these walls, For stony limits cannot hold love out."},
  {"Romeo", "If I profane with my unworthiest hand This holy shrine, the gentle sin is this: My lips, two blushing pilgrims, ready stand To smooth that rough touch with a tender kiss."},
  {"Romeo", "O, she doth teach the torches to burn bright! It seems she hangs upon the cheek of night Like a rich jewel in an Ethiop's ear; Beauty too rich for use, for earth too dear!"},
};

// Create an array of Juliets
Juliet juliets[] = {
  {"Juliet", "O Romeo, Romeo! wherefore art thou Romeo?"},
  {"Juliet", "Deny thy father and refuse thy name; Or, if thou wilt not, be but sworn my love, And I'll no longer be a Capulet."},
  {"Juliet", "My bounty is as boundless as the sea, My love as deep; the more I give to thee, The more I have, for both are infinite."},
  {"Juliet", "Good night, good night! Parting is such sweet sorrow, That I shall say good night till it be morrow."},
  {"Juliet", "O happy dagger! This is thy sheath; there rust, and let me die."},
};

// Print a random Romeo and Juliet quote
void print_quote() {
  // Get a random Romeo
  Romeo romeo = romeos[rand() % 5];

  // Get a random Juliet
  Juliet juliet = juliets[rand() % 5];

  // Print the quotes
  printf("%s\n", romeo.quote);
  printf("%s\n", juliet.quote);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Print a random Romeo and Juliet quote 10 times
  for (int i = 0; i < 10; i++) {
    print_quote();
  }

  return 0;
}