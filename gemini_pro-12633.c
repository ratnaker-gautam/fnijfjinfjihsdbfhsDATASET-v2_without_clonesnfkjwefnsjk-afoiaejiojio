//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int id;
  char *name;
  int age;
  char *city;
  char *occupation;
} Person;

Person *load_data(const char *filename, int *num_people) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  int num_lines = 0;
  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    num_lines++;
  }
  fclose(fp);

  Person *people = malloc(sizeof(Person) * num_lines);
  *num_people = num_lines;

  fp = fopen(filename, "r");
  int i = 0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *id_str = strtok(line, ",");
    int id = atoi(id_str);

    char *name = strtok(NULL, ",");

    char *age_str = strtok(NULL, ",");
    int age = atoi(age_str);

    char *city = strtok(NULL, ",");

    char *occupation = strtok(NULL, ",");

    people[i].id = id;
    people[i].name = malloc(strlen(name) + 1);
    strcpy(people[i].name, name);
    people[i].age = age;
    people[i].city = malloc(strlen(city) + 1);
    strcpy(people[i].city, city);
    people[i].occupation = malloc(strlen(occupation) + 1);
    strcpy(people[i].occupation, occupation);

    i++;
  }
  fclose(fp);

  return people;
}

void free_data(Person *people, int num_people) {
  for (int i = 0; i < num_people; i++) {
    free(people[i].name);
    free(people[i].city);
    free(people[i].occupation);
  }
  free(people);
}

int main() {
  int num_people;
  Person *people = load_data("data.csv", &num_people);

  // Do something with the data

  free_data(people, num_people);

  return 0;
}