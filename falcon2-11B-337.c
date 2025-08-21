//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the occurrences of a word in a string
int countWord(char *str, char *word) {
    int count = 0;
    while (*str!= '\0') {
        if (strncmp(str, word, strlen(word)) == 0) {
            count++;
        }
        str++;
    }
    return count;
}

int main() {
    char buffer[10000];
    FILE *file = fopen("logfile.txt", "r");

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    int num_occurrences[50];
    int num_words = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        char *word = strtok(buffer, " \t\n");
        while (word!= NULL) {
            num_words++;
            word = strtok(NULL, " \t\n");
        }
    }

    file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        char *word = strtok(buffer, " \t\n");
        while (word!= NULL) {
            int count = countWord(buffer, word);
            if (count > 0) {
                num_occurrences[count]++;
            }
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    int i;
    for (i = 0; i < 50; i++) {
        if (num_occurrences[i] > 0) {
            printf("Word %s occurs %d times\n", i + 1, num_occurrences[i]);
        }
    }

    return 0;
}