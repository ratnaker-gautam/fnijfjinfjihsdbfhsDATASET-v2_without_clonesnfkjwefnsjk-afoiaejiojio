//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: peaceful
// A tranquil C data mining expedition

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Our data sanctuary
typedef struct {
  char *name;
  int age;
  double income;
} Person;

// Our data haven
Person people[] = {
  {"Alice", 25, 50000},
  {"Bob", 30, 60000},
  {"Carol", 35, 70000},
  {"Dave", 40, 80000},
  {"Eve", 45, 90000}
};

// Size of our tranquil haven
#define NUM_PEOPLE 5

// Our peaceful data exploration
int main() {
  // Let's meet our serene people
  for (int i = 0; i < NUM_PEOPLE; i++) {
    printf("Name: %s, Age: %d, Income: %.2f\n", people[i].name, people[i].age, people[i].income);
  }
  printf("\n");

  // A gentle calculation of average age
  double average_age = 0.0;
  for (int i = 0; i < NUM_PEOPLE; i++) {
    average_age += people[i].age;
  }
  average_age /= NUM_PEOPLE;
  printf("Average age: %.2f\n\n", average_age);

  // A tranquil search for the wealthiest
  Person wealthiest = people[0];
  for (int i = 1; i < NUM_PEOPLE; i++) {
    if (people[i].income > wealthiest.income) {
      wealthiest = people[i];
    }
  }
  printf("Wealthiest person: %s\n\n", wealthiest.name);

  // A harmonious k-means clustering
  // We first randomly assign people to two clusters
  int clusters[NUM_PEOPLE] = {0, 0, 0, 0, 0};
  for (int i = 0; i < NUM_PEOPLE; i++) {
    clusters[i] = rand() % 2;
  }

  // Then, we iteratively move people to the closest cluster
  int changed = 1;
  while (changed) {
    changed = 0;
    for (int i = 0; i < NUM_PEOPLE; i++) {
      int closest_cluster = 0;
      double closest_distance = INFINITY;
      for (int j = 0; j < 2; j++) {
        double distance = 0.0;
        distance += pow(people[i].age - average_age, 2);
        distance += pow(people[i].income - 50000, 2);
        
        if (distance < closest_distance) {
          closest_distance = distance;
          closest_cluster = j;
        }
      }

      if (closest_cluster != clusters[i]) {
        clusters[i] = closest_cluster;
        changed = 1;
      }
    }
  }

  // Finally, we print the cluster assignments
  printf("Cluster assignments:\n");
  for (int i = 0; i < NUM_PEOPLE; i++) {
    printf("%s: Cluster %d\n", people[i].name, clusters[i]);
  }

  return 0;
}