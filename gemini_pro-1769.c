//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: creative
#include <stdio.h>
#include <string.h>

// Let's dive into a tale of strings and their adventures as we embark on a journey to calculate their Levenshtein Distance.

// First, let's define some functions that will serve as our trusty companions along the way.

// This function, my dear Watson, will determine the minimum of three integers.
int min(int a, int b, int c) {
  int min = a;
  if (b < min)
    min = b;
  if (c < min)
    min = c;
  return min;
}

// Now, let's introduce our main protagonist, the Levenshtein Distance Calculator.
int levenshtein(char *s1, char *s2) {
  // Let's discover the lengths of our daring adventurers, the strings.
  int len1 = strlen(s1);
  int len2 = strlen(s2);

  // Prepare our dynamic programming table, a matrix that will hold the secrets of their differences.
  int dp[len1 + 1][len2 + 1];

  // Initialize the first row and column of our table, setting the distances to the lengths of the strings.
  for (int i = 0; i <= len1; i++)
    dp[i][0] = i;
  for (int j = 0; j <= len2; j++)
    dp[0][j] = j;

  // Now, let's embark on a loop that will fill our table with the wisdom of Levenshtein.
  for (int i = 1; i <= len1; i++) {
    for (int j = 1; j <= len2; j++) {
      // If the characters are the same, they can dance together without changing, so the distance remains the same.
      if (s1[i - 1] == s2[j - 1])
        dp[i][j] = dp[i - 1][j - 1];
      // Otherwise, they may need to insert, delete, or substitute characters to find harmony.
      else
        dp[i][j] = min(dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + 1);
    }
  }

  // Finally, we have reached the destination of our journey, the bottom-right corner of the table, where the Levenshtein Distance awaits us.
  return dp[len1][len2];
}

// Let's put our hero to the test with some thrilling examples.
int main() {
  // Let's start with a simple case: "kitten" and "sitting".
  char s1[] = "kitten";
  char s2[] = "sitting";
  int distance = levenshtein(s1, s2);
  printf("The Levenshtein Distance between \"%s\" and \"%s\" is %d.\n", s1, s2, distance);

  // Now, let's try something a bit more challenging: "Saturday" and "Sunday".
  char s3[] = "Saturday";
  char s4[] = "Sunday";
  distance = levenshtein(s3, s4);
  printf("The Levenshtein Distance between \"%s\" and \"%s\" is %d.\n", s3, s4, distance);

  // And finally, let's see how our hero handles an empty string: "" and "hello".
  char s5[] = "";
  char s6[] = "hello";
  distance = levenshtein(s5, s6);
  printf("The Levenshtein Distance between \"%s\" and \"%s\" is %d.\n", s5, s6, distance);

  return 0;
}