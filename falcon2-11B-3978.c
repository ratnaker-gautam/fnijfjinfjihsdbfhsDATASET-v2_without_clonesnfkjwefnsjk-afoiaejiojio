//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

int main() {
    // Open the input text file
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Create an array to store the frequency of each word
    int word_freq[MAX_WORD_LENGTH];
    memset(word_freq, 0, sizeof(word_freq));

    // Read words from the file and count their frequency
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        word[strcspn(word, " \n")] = '\0';
        int freq = strlen(word);
        if (freq > MAX_WORD_LENGTH) {
            printf("Word too long: %s\n", word);
            continue;
        }
        word_freq[freq]++;
    }
    fclose(file);

    // Create a histogram to display the frequency of each word
    int num_bins = MAX_WORD_LENGTH + 1;
    int histogram[num_bins];
    memset(histogram, 0, sizeof(histogram));
    for (int i = 0; i < num_bins; i++) {
        histogram[i] = 0;
    }

    // Display the histogram
    printf("Word\tFrequency\n");
    for (int i = 0; i < num_bins; i++) {
        printf("%d\t", i);
        for (int j = 0; j < word_freq[i]; j++) {
            printf("#");
        }
        printf("\n");
    }

    return 0;
}