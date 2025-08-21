//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: artistic
// The Canvas of Creativity
  // A Database Simulation in Artistic Style

  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #define MAX_RECORDS 100
  #define MAX_NAME_LENGTH 25
  #define MAX_AGE 100

  // Structure to store records
  typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
  } record;

  // Function to insert a record
  void insert(record *arr, int size, char *name, int age) {
    int i;
    for (i = 0; i < size; i++) {
      if (arr[i].age == 0) {
        strcpy(arr[i].name, name);
        arr[i].age = age;
        break;
      }
    }
    if (i == size) {
      printf("Database is full, cannot insert more records\n");
    }
  }

  // Function to search for a record
  int search(record *arr, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
      if (strcmp(arr[i].name, name) == 0) {
        return i;
      }
    }
    return -1;
  }

  // Function to delete a record
  void delete(record *arr, int size, int index) {
    if (index >= 0 && index < size) {
      memcpy(arr[index].name, arr[size - 1].name, MAX_NAME_LENGTH);
      arr[index].age = arr[size - 1].age;
      size--;
    }
  }

  // Function to display all records
  void display(record *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
      printf("%d. %s (%d years old)\n", i + 1, arr[i].name, arr[i].age);
    }
  }

  int main() {
    record arr[MAX_RECORDS];
    int size = 0;

    // Insert some records
    insert(arr, MAX_RECORDS, "Alice", 25);
    insert(arr, MAX_RECORDS, "Bob", 30);
    insert(arr, MAX_RECORDS, "Charlie", 18);

    // Search for a record
    int index = search(arr, size, "Alice");
    if (index != -1) {
      printf("Found Alice at index %d\n", index);
    } else {
      printf("Not found\n");
    }

    // Delete a record
    delete(arr, size, 1);

    // Display all records
    display(arr, size);

    return 0;
  }