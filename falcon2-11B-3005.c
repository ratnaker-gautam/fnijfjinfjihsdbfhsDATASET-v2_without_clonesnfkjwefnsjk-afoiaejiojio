//Falcon2-11B DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: introspective
#include <stdio.h>

// Function to calculate Levenshtein distance between two strings
int levDistance(char* str1, char* str2) {
    // Initialize a 2D array to store the distances between each pair of characters
    int dist[26][26] = {0};

    // Loop over all pairs of characters in the two strings
    for(int i=0; i<strlen(str1); i++){
        for(int j=0; j<strlen(str2); j++){
            // Calculate the Levenshtein distance using a nested loop
            int min = i+1;
            if(j==0) min = j+1;
            else if(i==0) min = j+1;
            else {
                int deletion = dist[i-1][j] + 1;
                int insertion = dist[i][j-1] + 1;
                int substitution = dist[i-1][j-1] + 1;
                min = (deletion < insertion && deletion < substitution)? deletion : (insertion < substitution? insertion : substitution);
            }

            // Update the distance array with the calculated distances
            dist[i][j] = min;
        }
    }

    // Find the minimum distance by iterating through the distance array
    int minDist = 0;
    for(int k=0; k<26; k++){
        for(int l=0; l<26; l++){
            if(dist[k][l] < minDist){
                minDist = dist[k][l];
            }
        }
    }

    // Print the minimum distance as the result of the program
    printf("Levenshtein Distance between \"%s\" and \"%s\" is %d\n", str1, str2, minDist);

    return minDist;
}

int main() {
    char str1[] = "abc";
    char str2[] = "abcd";

    int distance = levDistance(str1, str2);

    return 0;
}