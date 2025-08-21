//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_LINE_SIZE 256
#define MAX_LOG_LEVELS 5

typedef struct {
    char level[10];
    int count;
} LogLevelCount;

void initialize_log_counts(LogLevelCount counts[]) {
    const char *levels[MAX_LOG_LEVELS] = {"DEBUG", "INFO", "WARNING", "ERROR", "FATAL"};
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        strcpy(counts[i].level, levels[i]);
        counts[i].count = 0;
    }
}

int get_log_level_index(const char *level, LogLevelCount counts[]) {
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        if (strcmp(level, counts[i].level) == 0) {
            return i;
        }
    }
    return -1; // Level not found
}

void print_summary(LogLevelCount counts[]) {
    printf("\nLog Level Summary:\n");
    for (int i = 0; i < MAX_LOG_LEVELS; i++) {
        printf("%s: %d\n", counts[i].level, counts[i].count);
    }
}

void analyze_log(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        return;
    }

    LogLevelCount counts[MAX_LOG_LEVELS];
    initialize_log_counts(counts);
    
    char line[LOG_LINE_SIZE];
    while (fgets(line, sizeof(line), file)) {
        char level[10];

        // Assuming log format: [TIMESTAMP] LEVEL: LOG MESSAGE
        if (sscanf(line, "[%*[^]]] %9[^:]:", level) == 1) {
            int index = get_log_level_index(level, counts);
            if (index != -1) {
                counts[index].count++;
            }
        }
    }

    fclose(file);
    
    print_summary(counts);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyze_log(argv[1]);
    return EXIT_SUCCESS;
}