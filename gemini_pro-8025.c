//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: medieval
// 'Tis a right merry tale of data mining, good gentlefolk!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our data, stored in a right proper array of strings.
char *data[] = {
  "A fair maiden, with eyes like sapphires",
  "A valiant knight, with a heart of gold",
  "A wise wizard, with knowledge untold",
  "A cunning rogue, with a silver tongue",
  "A gentle minstrel, with a voice like a lark",
};

// Our features, represented as an array of strings.
char *features[] = {
  "fair", "sapphires", "valiant", "gold", "wise",
  "wizard", "knowledge", "cunning", "silver", "gentle",
  "minstrel", "lark",
};

// Our algorithm, which shall sift through the data and find patterns.
void data_mine(char **data, char **features, int num_data, int num_features) {
  // Let us create a matrix to store the frequency of each feature in each data point.
  int matrix[num_data][num_features];
  memset(matrix, 0, sizeof(matrix));

  // Now, let us fill the matrix.
  for (int i = 0; i < num_data; i++) {
    for (int j = 0; j < num_features; j++) {
      if (strstr(data[i], features[j])) {
        matrix[i][j] = 1;
      }
    }
  }

  // Finally, let us print the matrix, so that we may marvel at the patterns it reveals.
  printf("Features | ");
  for (int i = 0; i < num_features; i++) {
    printf("%s | ", features[i]);
  }
  printf("\n");
  for (int i = 0; i < num_data; i++) {
    printf("%s | ", data[i]);
    for (int j = 0; j < num_features; j++) {
      printf("%d | ", matrix[i][j]);
    }
    printf("\n");
  }
}

// And now, let us call our algorithm and behold its insights!
int main() {
  // Prepare for our data mining adventure!
  int num_data = sizeof(data) / sizeof(data[0]);
  int num_features = sizeof(features) / sizeof(features[0]);

  // Invoke our algorithm, wise data miners!
  data_mine(data, features, num_data, num_features);

  // And thus endeth our tale of data mining, good gentlefolk!
  return 0;
}