//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Function to find the minimum of three integers
int min(int a, int b, int c) {
    if (a <= b && a <= c) return a;
    if (b <= a && b <= c) return b;
    return c;
}

// The mystical land of edit distance
int levenshtein(const char *s, const char *t) {
    int n = strlen(s);
    int m = strlen(t);
    int d[MAX][MAX]; // A matrix to store distances

    for (int i = 0; i <= n; i++) {
        d[i][0] = i; // Base case: transforming from s to an empty t
    }
    for (int j = 0; j <= m; j++) {
        d[0][j] = j; // Base case: transforming from an empty s to t
    }

    // The grand tour of characters
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = (s[i - 1] == t[j - 1]) ? 0 : 1; // Check if characters are the same
            d[i][j] = min(d[i - 1][j] + 1,        // Deletion
                          d[i][j - 1] + 1,        // Insertion
                          d[i - 1][j - 1] + cost); // Substitution
        }
    }

    // The final distance, the treasure hidden in the matrix
    return d[n][m];
}

void welcome() {
    printf("🏰 Welcome to the Land of Levenshtein! 🏰\n");
    printf("Let us embark on a journey to find the mystical distance between two strings!\n\n");
}

void input_strings(char *first, char *second) {
    printf("✨ Enter the first spell (string): ");
    fgets(first, MAX, stdin);
    first[strcspn(first, "\n")] = 0; // Removing newline character

    printf("✨ Enter the second spell (string): ");
    fgets(second, MAX, stdin);
    second[strcspn(second, "\n")] = 0; // Removing newline character
}

void reveal_distance(int distance) {
    printf("\n🔍 The magical distance between the spells is: %d\n", distance);
    if (distance == 0) {
        printf("🎉 They are identical! No spells required!\n");
    } else {
        printf("✨ Spells require %d edits to transform!\n", distance);
    }
}

int main() {
    char spell1[MAX];
    char spell2[MAX];

    welcome(); // Welcoming the user
    input_strings(spell1, spell2); // Getting the two spells (strings)

    // The mysterious calculation begins
    int distance = levenshtein(spell1, spell2);

    // The grand reveal of distance
    reveal_distance(distance);

    printf("\n🌌 Thanks for exploring the Land of Levenshtein! Until next time! 🌌\n");
    
    return 0;
}