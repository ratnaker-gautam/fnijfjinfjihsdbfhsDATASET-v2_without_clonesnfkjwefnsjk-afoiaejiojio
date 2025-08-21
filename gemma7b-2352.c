//Gemma-7B DATASET v1.0 Category: Database querying ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

int main()
{
  // Open a virtual database
  FILE* db = fopen("my_database.txt", "r");
  if (db == NULL)
  {
    perror("Error opening database");
    exit(1);
  }

  // Search for a customer named "Bob"
  char query[] = "Bob";
  int result = search_customer(db, query);

  // Print the results
  if (result)
  {
    printf("Customer found: %s\n", query);
  }
  else
  {
    printf("No customer found: %s\n", query);
  }

  // Close the database
  fclose(db);

  return 0;
}

int search_customer(FILE* db, char* query)
{
  // Read the database file line-by-line
  char line[1024];
  while (fgets(line, 1024, db) != NULL)
  {
    // Check if the line contains the customer's name
    if (strstr(line, query) != NULL)
    {
      return 1;
    }
  }

  return 0;
}