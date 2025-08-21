//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_USERS 1000

typedef struct {
    char username[50];
    int errorCount;
} User;

User users[MAX_USERS];
int userCount = 0;

void addUser(const char* username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            users[i].errorCount++;
            return;
        }
    }
    // If user not found, add new user
    strcpy(users[userCount].username, username);
    users[userCount].errorCount = 1;
    userCount++;
}

void printReport() {
    printf("\n--- Log Analysis Report ---\n");
    printf("Total Unique Users: %d\n", userCount);
    int totalErrors = 0;

    for (int i = 0; i < userCount; i++) {
        printf("User: %s, Error Count: %d\n", users[i].username, users[i].errorCount);
        totalErrors += users[i].errorCount;
    }

    printf("Total Errors Logged: %d\n", totalErrors);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Example log line format: "2023-10-12 10:00:00 ERROR: User alice failed to login"
        char timestamp[20], logLevel[10], username[50];
        if (sscanf(line, "%19s %9s ERROR: User %49s", timestamp, logLevel, username) == 3) {
            addUser(username);
        }
    }

    fclose(file);

    printReport();

    return EXIT_SUCCESS;
}