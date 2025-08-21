//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define MAX_USERS 100
#define MAX_LINE_LENGTH 256

typedef struct {
    int info_count;
    int warning_count;
    int error_count;
} LogStats;

typedef struct {
    char username[50];
} User;

void read_log_file(const char *filename, LogStats *stats, User users[], int *user_count);
void parse_log_line(const char *line, LogStats *stats, User users[], int *user_count);
int is_user_unique(const char *username, User users[], int user_count);

int main() {
    LogStats stats = {0, 0, 0};
    User users[MAX_USERS];
    int user_count = 0;

    const char *filename = "logfile.txt";
    read_log_file(filename, &stats, users, &user_count);

    printf("Log Analysis Results:\n");
    printf("Total Entries: %d\n", stats.info_count + stats.warning_count + stats.error_count);
    printf("INFO Count: %d\n", stats.info_count);
    printf("WARNING Count: %d\n", stats.warning_count);
    printf("ERROR Count: %d\n", stats.error_count);
    
    printf("\nUnique Users:\n");
    for (int i = 0; i < user_count; i++) {
        printf("%s\n", users[i].username);
    }

    return 0;
}

void read_log_file(const char *filename, LogStats *stats, User users[], int *user_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open log file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_log_line(line, stats, users, user_count);
    }

    fclose(file);
}

void parse_log_line(const char *line, LogStats *stats, User users[], int *user_count) {
    char username[50], severity[10], message[100];
    
    // Example log line format: timestamp username severity message
    int parsed = sscanf(line, "%*s %s %s %[^\n]", username, severity, message);
    if (parsed < 2) {
        return; // Skip lines that don't fit the expected format
    }
    
    // Update statistics based on log severity
    if (strcmp(severity, "INFO") == 0) {
        stats->info_count++;
    } else if (strcmp(severity, "WARNING") == 0) {
        stats->warning_count++;
    } else if (strcmp(severity, "ERROR") == 0) {
        stats->error_count++;
    }
    
    // Check for unique users
    if (is_user_unique(username, users, *user_count)) {
        strcpy(users[*user_count].username, username);
        (*user_count)++;
    }
}

int is_user_unique(const char *username, User users[], int user_count) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return 0; // Username already exists
        }
    }
    return 1; // Unique username
}