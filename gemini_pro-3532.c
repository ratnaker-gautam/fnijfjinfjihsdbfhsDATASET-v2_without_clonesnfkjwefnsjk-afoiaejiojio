//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME 32

typedef struct {
  char name[MAX_NAME];
  int age;
  float salary;
} person_t;

person_t people[MAX_ROWS][MAX_COLS];

int main() {
  int i, j;
  char line[1024];

  // Read the data from the CSV file
  FILE *fp = fopen("people.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  for (i = 0; i < MAX_ROWS; i++) {
    if (fgets(line, sizeof(line), fp) == NULL) {
      break;
    }

    // Parse the line and store the data in the array
    char *fields[3];
    int field_count = 0;
    char *field = strtok(line, ",");
    while (field != NULL) {
      fields[field_count++] = field;
      field = strtok(NULL, ",");
    }

    if (field_count != 3) {
      fprintf(stderr, "Error: Invalid line in CSV file\n");
      continue;
    }

    strcpy(people[i][0].name, fields[0]);
    people[i][0].age = atoi(fields[1]);
    people[i][0].salary = atof(fields[2]);
  }

  fclose(fp);

  // Print the data in the array
  for (i = 0; i < MAX_ROWS; i++) {
    for (j = 0; j < MAX_COLS; j++) {
      printf("%s, %d, %f\n", people[i][j].name, people[i][j].age, people[i][j].salary);
    }
  }

  return 0;
}