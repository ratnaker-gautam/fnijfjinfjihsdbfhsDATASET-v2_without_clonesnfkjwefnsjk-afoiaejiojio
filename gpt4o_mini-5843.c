//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_LINES 100
#define LINE_LENGTH 256

// Structure to hold line data
typedef struct {
    char lines[MAX_LINES][LINE_LENGTH];
    int line_count;
} LineData;

LineData line_data;
pthread_mutex_t mutex;

// Function to read lines from a file
void *read_lines(void *arg) {
    FILE *file = fopen("input.txt", "r");
    if (!file) {
        perror("Failed to open the file");
        pthread_exit(NULL);
    }

    int count = 0;
    while (fgets(line_data.lines[count], LINE_LENGTH, file) && count < MAX_LINES) {
        count++;
    }
    line_data.line_count = count;

    fclose(file);
    pthread_exit(NULL);
}

// Function to convert lines to uppercase
void *convert_to_uppercase(void *arg) {
    for (int i = 0; i < line_data.line_count; i++) {
        pthread_mutex_lock(&mutex);
        for (int j = 0; line_data.lines[i][j] != '\0'; j++) {
            line_data.lines[i][j] = toupper(line_data.lines[i][j]);
        }
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

// Function to count vowels in lines
void *count_vowels(void *arg) {
    for (int i = 0; i < line_data.line_count; i++) {
        pthread_mutex_lock(&mutex);
        int vowel_count = 0;
        for (int j = 0; line_data.lines[i][j] != '\0'; j++) {
            char ch = tolower(line_data.lines[i][j]);
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                vowel_count++;
            }
        }
        fprintf(stdout, "Line %d - Vowel Count: %d\n", i + 1, vowel_count);
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    pthread_mutex_init(&mutex, NULL);

    // Start reading lines from file
    pthread_create(&threads[0], NULL, read_lines, NULL);
    pthread_join(threads[0], NULL);

    // Start processing lines (uppercase conversion and vowel counting)
    pthread_create(&threads[1], NULL, convert_to_uppercase, NULL);
    pthread_create(&threads[2], NULL, count_vowels, NULL);
    
    // Wait for both threads to finish
    pthread_join(threads[1], NULL);
    pthread_join(threads[2], NULL);

    // Print the processed lines
    printf("\nProcessed Lines:\n");
    for (int i = 0; i < line_data.line_count; i++) {
        printf("%s", line_data.lines[i]);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}