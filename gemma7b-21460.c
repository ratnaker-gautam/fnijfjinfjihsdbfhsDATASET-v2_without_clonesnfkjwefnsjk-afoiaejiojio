//Gemma-7B DATASET v1.0 Category: Data mining ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to read and preprocess data
void read_data(char **data, int *num_records) {
  FILE *fp;
  fp = fopen("data.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Count the number of records
  int num_records_temp = 0;
  char line[1024];
  while (fgets(line, 1024, fp) != NULL) {
    num_records_temp++;
  }
  *num_records = num_records_temp;

  // Allocate memory for data
  *data = (char *)malloc((*num_records) * 1024);
  if (*data == NULL) {
    perror("Error allocating memory");
    exit(1);
  }

  // Read data from file
  rewind(fp);
  int i = 0;
  while (fgets(line, 1024, fp) != NULL) {
    strcpy((*data) + i * 1024, line);
    i++;
  }

  fclose(fp);
}

// Function to find frequent itemsets
void find_frequent_itemsets(char **data, int num_records, int minsup) {
  // Create a hash table to store itemsets
  int **hash_table = (int **)malloc(num_records * sizeof(int *));
  for (int i = 0; i < num_records; i++) {
    hash_table[i] = (int *)malloc(1024 * sizeof(int));
  }

  // Traverse the data and build the hash table
  for (int i = 0; i < num_records; i++) {
    char *itemset = data[i];
    for (int j = 0; itemset[j] != '\0'; j++) {
      int itemset_hash = itemset[j] * num_records;
      hash_table[itemset_hash][itemset[j]]++;
    }
  }

  // Find frequent itemsets
  for (int i = 0; i < num_records; i++) {
    for (int j = 0; hash_table[i][j] >= minsup; j++) {
      printf("%c ", hash_table[i][j]);
    }
    printf("\n");
  }

  // Free the hash table
  for (int i = 0; i < num_records; i++) {
    free(hash_table[i]);
  }
  free(hash_table);
}

int main() {
  char **data;
  int num_records;
  read_data(data, &num_records);
  find_frequent_itemsets(data, num_records, 5);
  return 0;
}