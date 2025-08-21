//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to calculate the beauty score of an HTML tag
int calculate_beauty_score(char *tag) {
  int score = 0;
  int count = 0;

  // Calculate the length of the tag
  int len = strlen(tag);

  // Check for tags with odd length
  if (len % 2 == 1) {
    score += 10;
  }

  // Check for tags with even length
  else {
    score += len / 2;
  }

  // Check for tags with more than 5 characters
  if (len > 5) {
    score += (len - 5) / 2;
  }

  // Check for tags with less than 5 characters
  else {
    score -= 5;
  }

  // Check for tags with uppercase letters
  for (int i = 0; i < len; i++) {
    if (tag[i] == 'A' || tag[i] == 'C' || tag[i] == 'E') {
      score += 2;
    }
  }

  // Check for tags with lowercase letters
  for (int i = 0; i < len; i++) {
    if (tag[i] == 'a' || tag[i] == 'c' || tag[i] == 'e') {
      score -= 2;
    }
  }

  // Check for tags with digits
  for (int i = 0; i < len; i++) {
    if (tag[i] >= '0' && tag[i] <= '9') {
      score -= 3;
    }
  }

  // Check for tags with special characters
  for (int i = 0; i < len; i++) {
    if (tag[i] == '!' || tag[i] == '?' || tag[i] == '.' || tag[i] == ',' || tag[i] == ':') {
      score += 1;
    }
  }

  return score;
}

// Function to beautify an HTML document
void beautify_html(char *html) {
  int len = strlen(html);
  char *new_html = (char *)calloc(len + 1, sizeof(char));

  // Iterate through the HTML document
  for (int i = 0; i < len; i++) {
    char current_tag[50];
    int current_score = 0;

    // Check for start tags
    if (html[i] == '<') {
      // Extract the tag name and attributes
      strcpy(current_tag, &html[i + 1]);
      int j = strcspn(current_tag, ">");
      current_tag[j] = '\0';

      // Calculate the beauty score of the tag
      current_score = calculate_beauty_score(current_tag);

      // Add the tag to the new HTML document
      strcat(new_html, current_tag);

      // Check for end tags
      if (html[i + j + 1] == '>') {
        // Add the end tag to the new HTML document
        strcat(new_html, "</");
        strcat(new_html, current_tag);
        strcat(new_html, ">");
      }
    }

    // Check for text content
    else if (html[i] != '<' && html[i] != '>') {
      // Add the text content to the new HTML document
      strcat(new_html, &html[i]);
    }
  }

  // Print the beautified HTML document
  printf("%s\n", new_html);

  free(new_html);
}

int main() {
  char html[] = "<html><body>Hello <b>world</b>!</body></html>";

  beautify_html(html);

  return 0;
}