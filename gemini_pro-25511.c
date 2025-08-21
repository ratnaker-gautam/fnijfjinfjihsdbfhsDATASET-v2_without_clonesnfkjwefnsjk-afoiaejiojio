//GEMINI-pro DATASET v1.0 Category: File handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Open a file called "love_letter.txt" for reading
  FILE *fp = fopen("love_letter.txt", "r");

  // Check if the file was opened successfully
  if (fp == NULL) {
    printf("Error opening file!\n");
    return 1;
  }

  // Read the contents of the file into a buffer
  char buffer[256];
  fread(buffer, sizeof(char), 256, fp);

  // Close the file
  fclose(fp);

  // Create a new file called "my_love.txt" for writing
  fp = fopen("my_love.txt", "w");

  // Check if the file was created successfully
  if (fp == NULL) {
    printf("Error creating file!\n");
    return 1;
  }

  // Write the contents of the buffer to the new file
  fwrite(buffer, sizeof(char), strlen(buffer), fp);

  // Close the file
  fclose(fp);

  // Open the file "my_love.txt" for appending
  fp = fopen("my_love.txt", "a");

  // Check if the file was opened successfully
  if (fp == NULL) {
    printf("Error appending to file!\n");
    return 1;
  }

  // Append a special message to the file
  char message[] = "I love you more than words can say.\n";
  fwrite(message, sizeof(char), strlen(message), fp);

  // Close the file
  fclose(fp);

  printf("Your love letter has been created and saved as my_love.txt.\n");

  return 0;
}