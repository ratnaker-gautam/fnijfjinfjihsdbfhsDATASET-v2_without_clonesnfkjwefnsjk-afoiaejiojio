//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// Define the costs for insertion, deletion, and substitution.
#define INSERTION_COST 1
#define DELETION_COST 1
#define SUBSTITUTION_COST 1

// Calculate the Levenshtein distance between two strings.
int levenshtein_distance(char *str1, char *str2) {
  // Create a matrix to store the Levenshtein distances.
  int matrix[strlen(str1) + 1][strlen(str2) + 1];

  // Initialize the first row and column of the matrix.
  for (int i = 0; i <= strlen(str1); i++) {
    matrix[i][0] = i * INSERTION_COST;
  }
  for (int j = 0; j <= strlen(str2); j++) {
    matrix[0][j] = j * DELETION_COST;
  }

  // Calculate the Levenshtein distances for the rest of the matrix.
  for (int i = 1; i <= strlen(str1); i++) {
    for (int j = 1; j <= strlen(str2); j++) {
      if (str1[i - 1] == str2[j - 1]) {
        matrix[i][j] = matrix[i - 1][j - 1];
      } else {
        matrix[i][j] = fmin(
            matrix[i - 1][j] + INSERTION_COST,
            fmin(matrix[i][j - 1] + DELETION_COST,
                 matrix[i - 1][j - 1] + SUBSTITUTION_COST));
      }
    }
  }

  // Return the Levenshtein distance.
  return matrix[strlen(str1)][strlen(str2)];
}

// Print a Romeo and Juliet-style message using the Levenshtein distance.
void print_romeo_and_juliet_message(char *str1, char *str2) {
  // Calculate the Levenshtein distance between the two strings.
  int distance = levenshtein_distance(str1, str2);

  // Print the message.
  printf("My mistress' eyes are nothing like the sun;\n");
  printf("Coral is far more red than her lips' red;\n");
  printf("If snow be white, why then her breasts are dun;\n");
  printf("If hairs be wires, black wires grow on her head.\n");
  printf("\n");
  printf("I have seen roses damasked, red and white,\n");
  printf("But no such roses see I in her cheeks;\n");
  printf("And in some perfumes is there more delight\n");
  printf("Than in the breath that from my mistress reeks.\n");
  printf("\n");
  printf("I love to hear her speak, yet well I know\n");
  printf("That music hath a far more pleasing sound;\n");
  printf("I grant I never saw a goddess go;\n");
  printf("My mistress, when she walks, treads on the ground.\n");
  printf("\n");
  printf("And yet, by heaven, I think my love as rare\n");
  printf("As any she belied with false compare.\n");

  // Print the Levenshtein distance.
  printf("\nThe Levenshtein distance between the two strings is %d.\n", distance);
}

int main() {
  // Define the two strings.
  char *str1 = "Romeo, Romeo! Wherefore art thou Romeo?";
  char *str2 = "Juliet, Juliet! Wherefore art thou Juliet?";

  // Print the Romeo and Juliet-style message.
  print_romeo_and_juliet_message(str1, str2);

  return 0;
}