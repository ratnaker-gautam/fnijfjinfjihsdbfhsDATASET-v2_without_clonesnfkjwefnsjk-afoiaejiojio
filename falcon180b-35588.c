//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: irregular
#include <stdio.h>

// Define a function that takes an integer as a parameter
int my_function(int x) {
  return x + 1;
}

// Define a struct called "person"
struct person {
  char name[50];
  int age;
};

// Define an array of person structs
struct person people[] = {
  {"Alice", 25},
  {"Bob", 30},
  {"Charlie", 20}
};

// Define a function that prints out a person's name and age
void print_person(struct person p) {
  printf("Name: %s\n", p.name);
  printf("Age: %d\n", p.age);
}

// Define a function that takes an array of person structs and prints out each person's name and age
void print_people(struct person people[], int num_people) {
  for (int i = 0; i < num_people; i++) {
    print_person(people[i]);
  }
}

// Define a function that takes an array of person structs and sorts them by age in ascending order
void sort_people(struct person people[], int num_people) {
  for (int i = 0; i < num_people - 1; i++) {
    for (int j = i + 1; j < num_people; j++) {
      if (people[i].age > people[j].age) {
        struct person temp = people[i];
        people[i] = people[j];
        people[j] = temp;
      }
    }
  }
}

// Define the main function
int main() {
  // Call the print_people function to print out the names and ages of each person in the people array
  print_people(people, 3);

  // Call the my_function function to add 1 to the integer 5
  int x = 5;
  int result = my_function(x);
  printf("The result is: %d\n", result);

  // Call the sort_people function to sort the people array by age in ascending order
  sort_people(people, 3);

  // Call the print_people function again to print out the sorted names and ages of each person in the people array
  print_people(people, 3);

  return 0;
}