//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

// Define surrealist data types
typedef struct {
  int x;
  char *y;
} surreal_data;

int main() {
  // Initialize surrealist data
  surreal_data data[] = {
    {1, "absurd"},
    {2, "dreamlike"},
    {3, "fantastic"},
    {4, "imaginary"},
    {5, "mystical"},
    {6, "weird"},
    {7, "bizarre"},
    {8, "strange"},
    {9, "unusual"},
    {10, "peculiar"}
  };

  // Define surrealist search function
  surreal_data search(int n, surreal_data data[], char *key) {
    surreal_data result;
    int i;

    for (i = 0; i < n; i++) {
      if (strcmp(data[i].y, key) == 0) {
        result.x = data[i].x;
        result.y = data[i].y;
        return result;
      }
    }

    result.x = -1;
    result.y = "not found";
    return result;
  }

  // Perform surrealist search
  surreal_data found = search(10, data, "unusual");

  // Print surrealist search results
  if (found.x == -1) {
    printf("The surrealist data '%s' was not found.\n", found.y);
  } else {
    printf("The surrealist data '%s' has index %d.\n", found.y, found.x);
  }

  return 0;
}