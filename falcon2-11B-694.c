//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main()
{
    // Open the log file for reading
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file\n");
        return 1;
    }
    
    // Read the log file line by line
    char line[256];
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        // Remove any leading/trailing whitespace and convert to lowercase
        strncpy(line, line, sizeof(line) - 1);
        line[strcspn(line, "\n")] = '\0';
        for (int i = 0; line[i]!= '\0'; i++)
            line[i] = tolower(line[i]);
        
        // Split the line into words
        char *word;
        char *word_array[256];
        word = strtok(line, " ");
        int word_count = 1;
        while (word!= NULL) {
            word_array[word_count] = word;
            word_count++;
            word = strtok(NULL, " ");
        }
        
        // Count the occurrences of each word in the array
        int occurrences[word_count];
        memset(occurrences, 0, sizeof(occurrences));
        for (int i = 0; i < word_count; i++) {
            if (strlen(word_array[i]) > 0) {
                occurrences[i]++;
            }
        }
        
        // Sort the array of words by frequency
        int min_index = 0;
        int max_index = word_count - 1;
        int temp;
        while (max_index > min_index) {
            min_index++;
            max_index--;
            if (occurrences[min_index] < occurrences[max_index]) {
                temp = occurrences[max_index];
                occurrences[max_index] = occurrences[min_index];
                occurrences[min_index] = temp;
            }
        }
        
        // Print the top N most common words
        int top_n = 10;
        for (int i = 0; i < top_n; i++) {
            if (occurrences[i] > 0) {
                printf("%s: %d\n", word_array[i], occurrences[i]);
            }
        }
    }
    
    // Close the log file
    fclose(log_file);
    
    return 0;
}