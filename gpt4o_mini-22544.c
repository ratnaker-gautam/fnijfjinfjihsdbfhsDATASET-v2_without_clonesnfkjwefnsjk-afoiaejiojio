//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_LINE_SIZE 256
#define NUM_LOG_FILE 3

// Jokes for dishing out when the log goes awry
const char *jokes[] = {
    "Why do programmers prefer dark mode? Because light attracts bugs!",
    "Why do Java developers wear glasses? Because they don’t see sharp!",
    "Why did the programmer quit his job? Because he didn’t get arrays!",
    "Why did the chicken join a band? Because it had the drumsticks!"
};

// Function to simulate log reading
void read_log(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Can't open log file %s. Did you check if it's on log island?\n", filename);
        return; // Quitting like a coward!
    }

    char line[MAX_LINE_SIZE];
    int line_count = 0;

    printf("\nReading log file: %s\n", filename);
    while (fgets(line, sizeof(line), file)) {
        line_count++;
        if (strstr(line, "ERROR")) {
            printf("[ERROR Line %d]: %s", line_count, line);
            // Tell a funny joke when ERROR is found
            printf("Joke time! %s\n", jokes[rand() % (sizeof(jokes)/sizeof(jokes[0]))]);
        } else {
            printf("[Line %d]: %s", line_count, line);
        }
    }

    fclose(file);
    printf("Finished reading the log file. Total lines: %d\n", line_count);
}

// Function to generate random log files with varying content
void generate_log(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Can't create log file %s. Is your cat sitting on the keyboard?\n", filename);
        return; // Even the cat can joke with logs!
    }

    // Generate logs with a mix of lines
    for (int i = 0; i < 50; i++) {
        if (rand() % 5 == 0) {
            // 20% chance of an ERROR line
            fprintf(file, "ERROR: Something went wrong at line %d.\n", i);
        } else {
            // The rest are just normal logs
            fprintf(file, "INFO: All is well at line %d.\n", i);
        }
    }

    fclose(file);
    printf("Log file %s generated with funny lines!\n", filename);
}

int main() {
    srand(time(NULL)); // Seed the random number generator to amuse us

    printf("Welcome to the Log Analysis Circus!\n");
    for (int i = 0; i < NUM_LOG_FILE; i++) {
        char filename[20];
        sprintf(filename, "log_file_%d.txt", i + 1);
        generate_log(filename);
    }

    // Now let's read back these logs to enjoy the show!
    for (int i = 0; i < NUM_LOG_FILE; i++) {
        char filename[20];
        sprintf(filename, "log_file_%d.txt", i + 1);
        read_log(filename);
    }

    printf("All logs processed! Thank you for attending the Log Analysis Circus! Remember the jokes, or suffer in silence!\n");
    return 0;
}