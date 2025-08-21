//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATIENTS 100
#define MAX_ATTRIBUTES 10
#define MAX_VALUES 10

typedef struct {
  char *name;
  int age;
  char *sex;
  char *occupation;
  char *address;
  char *phone_number;
  char *email_address;
  char *medical_history;
} patient_t;

typedef struct {
  char *name;
  int value;
} attribute_t;

typedef struct {
  char *name;
  char **values;
} value_t;

patient_t patients[MAX_PATIENTS];
attribute_t attributes[MAX_ATTRIBUTES];
value_t values[MAX_VALUES];

int num_patients = 0;
int num_attributes = 0;
int num_values = 0;

void read_data() {
  FILE *fp;
  char line[1024];
  char *token;

  fp = fopen("data.csv", "r");
  if (fp == NULL) {
    perror("Error opening data file");
    exit(EXIT_FAILURE);
  }

  while (fgets(line, sizeof(line), fp)) {
    token = strtok(line, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].name = strdup(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].age = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].sex = strdup(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].occupation = strdup(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].address = strdup(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].phone_number = strdup(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].email_address = strdup(token);

    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }

    patients[num_patients].medical_history = strdup(token);

    num_patients++;
  }

  fclose(fp);
}

void print_data() {
  int i;

  printf("Patients:\n");
  for (i = 0; i < num_patients; i++) {
    printf("%s, %d, %s, %s, %s, %s, %s, %s\n", patients[i].name, patients[i].age, patients[i].sex, patients[i].occupation, patients[i].address, patients[i].phone_number, patients[i].email_address, patients[i].medical_history);
  }

  printf("\nAttributes:\n");
  for (i = 0; i < num_attributes; i++) {
    printf("%s, %d\n", attributes[i].name, attributes[i].value);
  }

  printf("\nValues:\n");
  for (i = 0; i < num_values; i++) {
    printf("%s, %s\n", values[i].name, values[i].values[0]);
  }
}

int main() {
  read_data();
  print_data();

  return 0;
}