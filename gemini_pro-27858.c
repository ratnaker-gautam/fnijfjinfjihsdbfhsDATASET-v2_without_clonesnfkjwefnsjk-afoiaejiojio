//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_FIELDS 10

// Function to split a line into fields
// Returns the number of fields in the line
int split_line(char *line, char **fields, int max_fields)
{
  int num_fields = 0;
  char *p = line;
  char *start = line;

  while (*p != '\0' && num_fields < max_fields)
  {
    // Skip leading whitespace
    while (*p == ' ')
    {
      p++;
    }

    // Start of a field
    start = p;

    // Find the end of the field
    while (*p != '\0' && *p != ',')
    {
      p++;
    }

    // Copy the field into the array
    if (*p == ',')
    {
      *p = '\0';
      fields[num_fields] = strdup(start);
      num_fields++;
      p++;
    }
    else
    {
      fields[num_fields] = strdup(start);
      num_fields++;
    }
  }

  return num_fields;
}

// Function to read a CSV file and print its contents
void read_csv(char *filename)
{
  FILE *fp;
  char line[MAX_LINE_LEN];
  char *fields[MAX_FIELDS];

  // Open the file
  fp = fopen(filename, "r");
  if (fp == NULL)
  {
    perror("Error opening file");
    return;
  }

  // Read each line of the file
  while (fgets(line, MAX_LINE_LEN, fp) != NULL)
  {
    // Split the line into fields
    int num_fields = split_line(line, fields, MAX_FIELDS);

    // Print the fields
    for (int i = 0; i < num_fields; i++)
    {
      printf("%s ", fields[i]);
      free(fields[i]);
    }
    printf("\n");
  }

  // Close the file
  fclose(fp);
}

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    printf("Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  read_csv(argv[1]);

  return EXIT_SUCCESS;
}