//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

int main()
{
  // Declare and initialize variables
  char str1[MAX_STR_LEN] = "Hello, world!";
  char str2[MAX_STR_LEN];
  int len1, len2;

  // Get the length of the strings
  len1 = strlen(str1);
  len2 = strlen(str2);

  // Check if the strings are of equal length
  if (len1 != len2)
  {
    printf("The strings are not of equal length.\n");
    return 1;
  }

  // Compare the strings
  int result = strcmp(str1, str2);

  // Print the result of the comparison
  if (result == 0)
  {
    printf("The strings are equal.\n");
  }
  else if (result < 0)
  {
    printf("The string \"%s\" is less than the string \"%s\".\n", str1, str2);
  }
  else
  {
    printf("The string \"%s\" is greater than the string \"%s\".\n", str1, str2);
  }

  // Concatenate the strings
  strcat(str2, str1);

  // Print the concatenated string
  printf("The concatenated string is: %s\n", str2);

  // Copy the string str1 to str2
  strcpy(str2, str1);

  // Print the copied string
  printf("The copied string is: %s\n", str2);

  // Find the first occurrence of the character 'l' in the string str1
  char *ptr = strchr(str1, 'l');

  // Check if the character was found
  if (ptr != NULL)
  {
    printf("The first occurrence of the character 'l' in the string \"%s\" is at index %ld.\n", str1, ptr - str1);
  }
  else
  {
    printf("The character 'l' was not found in the string \"%s\".\n", str1);
  }

  // Find the last occurrence of the character 'l' in the string str1
  ptr = strrchr(str1, 'l');

  // Check if the character was found
  if (ptr != NULL)
  {
    printf("The last occurrence of the character 'l' in the string \"%s\" is at index %ld.\n", str1, ptr - str1);
  }
  else
  {
    printf("The character 'l' was not found in the string \"%s\".\n", str1);
  }

  // Reverse the string str1
  int i, j;
  for (i = 0, j = len1 - 1; i < j; i++, j--)
  {
    char temp = str1[i];
    str1[i] = str1[j];
    str1[j] = temp;
  }

  // Print the reversed string
  printf("The reversed string is: %s\n", str1);

  // Convert the string str1 to lowercase
  for (i = 0; i < len1; i++)
  {
    str1[i] = tolower(str1[i]);
  }

  // Print the lowercase string
  printf("The lowercase string is: %s\n", str1);

  // Convert the string str1 to uppercase
  for (i = 0; i < len1; i++)
  {
    str1[i] = toupper(str1[i]);
  }

  // Print the uppercase string
  printf("The uppercase string is: %s\n", str1);

  // Remove all whitespace characters from the string str1
  int k = 0;
  for (i = 0; i < len1; i++)
  {
    if (str1[i] != ' ' && str1[i] != '\t' && str1[i] != '\n')
    {
      str1[k++] = str1[i];
    }
  }
  str1[k] = '\0';

  // Print the string with no whitespace characters
  printf("The string with no whitespace characters is: %s\n", str1);

  return 0;
}