//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Romeo and Juliet
// The Montagues and Capulets, feuding families in fair Verona.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo, a Montague, loves Juliet, a Capulet.
typedef struct {
  char *name;
  char *family;
  int age;
} Person;

// Friar Laurence, a wise old man, tries to reconcile the families.
typedef struct {
  char *name;
  char *order;
} Friar;

// The CSV file contains a list of people and their families.
#define CSV_FILE "people.csv"

// Function to read a CSV file and store the data in an array of Person structs.
Person *read_csv(const char *filename, int *num_people) {
  // Open the CSV file.
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening file %s\n", filename);
    return NULL;
  }

  // Count the number of lines in the CSV file.
  int num_lines = 0;
  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    num_lines++;
  }

  // Allocate memory for the array of Person structs.
  Person *people = malloc(sizeof(Person) * num_lines);
  if (people == NULL) {
    fprintf(stderr, "Error allocating memory for %d people\n", num_lines);
    fclose(fp);
    return NULL;
  }

  // Rewind the file pointer to the beginning of the file.
  rewind(fp);

  // Read the CSV file and store the data in the array of Person structs.
  int i = 0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Split the line into fields.
    char *fields[3];
    int num_fields = split_line(line, fields, 3);
    if (num_fields != 3) {
      fprintf(stderr, "Error parsing line %d in file %s\n", i + 1, filename);
      fclose(fp);
      free(people);
      return NULL;
    }

    // Store the data in the Person struct.
    people[i].name = strdup(fields[0]);
    people[i].family = strdup(fields[1]);
    people[i].age = atoi(fields[2]);

    i++;
  }

  // Close the CSV file.
  fclose(fp);

  // Return the array of Person structs.
  *num_people = num_lines;
  return people;
}

// Function to split a line into fields.
int split_line(char *line, char **fields, int max_fields) {
  int num_fields = 0;
  char *field = strtok(line, ",");
  while (field != NULL && num_fields < max_fields) {
    fields[num_fields] = field;
    num_fields++;
    field = strtok(NULL, ",");
  }

  return num_fields;
}

// Function to print an array of Person structs.
void print_people(Person *people, int num_people) {
  for (int i = 0; i < num_people; i++) {
    printf("%s, %s, %d\n", people[i].name, people[i].family, people[i].age);
  }
}

int main() {
  // Read the CSV file.
  int num_people;
  Person *people = read_csv(CSV_FILE, &num_people);
  if (people == NULL) {
    return EXIT_FAILURE;
  }

  // Print the people.
  print_people(people, num_people);

  // Free the memory allocated for the people.
  for (int i = 0; i < num_people; i++) {
    free(people[i].name);
    free(people[i].family);
  }
  free(people);

  return EXIT_SUCCESS;
}