//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 1000

int main() {
  // Read input data
  int num_items, num_transactions;
  scanf("%d %d", &num_items, &num_transactions);

  int transactions[MAX_TRANSACTIONS][MAX_ITEMS];
  for (int i = 0; i < num_transactions; i++) {
    for (int j = 0; j < num_items; j++) {
      scanf("%d", &transactions[i][j]);
    }
  }

  // Create a co-occurrence matrix
  int co_occurrence_matrix[MAX_ITEMS][MAX_ITEMS];
  memset(co_occurrence_matrix, 0, sizeof(co_occurrence_matrix));

  for (int i = 0; i < num_transactions; i++) {
    for (int j = 0; j < num_items; j++) {
      if (transactions[i][j] == 1) {
        for (int k = 0; k < num_items; k++) {
          if (transactions[i][k] == 1) {
            co_occurrence_matrix[j][k]++;
          }
        }
      }
    }
  }

  // Find frequent itemsets
  int min_support = 2;  // Minimum support threshold
  int frequent_itemsets[MAX_ITEMS][MAX_ITEMS];
  int num_frequent_itemsets = 0;

  for (int i = 0; i < num_items; i++) {
    for (int j = i + 1; j < num_items; j++) {
      if (co_occurrence_matrix[i][j] >= min_support) {
        frequent_itemsets[num_frequent_itemsets][0] = i;
        frequent_itemsets[num_frequent_itemsets][1] = j;
        num_frequent_itemsets++;
      }
    }
  }

  // Print frequent itemsets
  printf("Frequent itemsets:\n");
  for (int i = 0; i < num_frequent_itemsets; i++) {
    printf("{%d, %d}\n", frequent_itemsets[i][0], frequent_itemsets[i][1]);
  }

  return 0;
}