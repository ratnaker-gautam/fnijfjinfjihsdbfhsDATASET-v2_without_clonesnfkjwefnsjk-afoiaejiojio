//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the beauty score of an HTML tag
int calculate_beauty_score(char *tag) {
  int score = 0;
  int count = 0;
  int prev_count = 0;
  int prev_score = 0;

  // Iterate through each character of the tag
  for (int i = 0; i < strlen(tag); i++) {
    // Check if the current character is a whitespace
    if (isspace(tag[i])) {
      // If it is, increment the count of whitespace
      count++;
    } else {
      // If it is not, reset the count of whitespace
      count = 0;
    }

    // Check if the current character is a closing bracket
    if (tag[i] == '>') {
      // If it is, increment the score by the beauty factor
      score += (count / 2) * (prev_score - score);
      count = 0;
      prev_score = score;
      prev_count = 0;
    }
  }

  // Calculate the final beauty score
  score += (count / 2) * (prev_score - score);

  return score;
}

// Function to print the beautified HTML code
void print_beautified_code(char *html) {
  char *tag;
  int score;

  // Iterate through each line of the HTML code
  for (int i = 0; i < strlen(html); i++) {
    // Check if the current character is a newline
    if (html[i] == '\n') {
      // If it is, print a newline character
      printf("\n");
    } else {
      // If it is not, check if the current character is an opening bracket
      if (html[i] == '<') {
        // If it is, extract the tag name and calculate its beauty score
        tag = html + i + 1;
        score = calculate_beauty_score(tag);

        // Print the beautified tag with the calculated score
        printf(" <%d>%s", score, tag);
        i += strlen(tag) - 1;
      } else {
        // If it is not an opening bracket, print the character
        printf("%c", html[i]);
      }
    }
  }
}

int main() {
  char html[] = "<html><body>Hello World!<p>This is a paragraph</p><ul><li>This is a list item</li></ul></body></html>";

  // Beautify the HTML code
  print_beautified_code(html);

  return 0;
}