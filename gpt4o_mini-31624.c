//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_URL_LENGTH 256
#define FILENAME "url_count.txt"

void display_count(const char *url);
void increment_count(const char *url);
void reset_count();
void process_command(const char *command, const char *url);

int main() {
    char command[10];
    char url[MAX_URL_LENGTH];

    // Initialize or reset the count file
    reset_count();

    printf("Welcome to the URL Counter Plugin!\n");
    printf("Commands:\n");
    printf("  visit <URL> : Increment count for this URL\n");
    printf("  count <URL> : Display count for this URL\n");
    printf("  exit        : Exit the program\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        
        // Parse input
        if (sscanf(command, "visit %255s", url) == 1) {
            increment_count(url);
            printf("Visit recorded for %s\n", url);
        } else if (sscanf(command, "count %255s", url) == 1) {
            display_count(url);
        } else if (strcmp(command, "exit\n") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}

void increment_count(const char *url) {
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        perror("Could not open count file");
        return;
    }
    fprintf(file, "%s\n", url);
    fclose(file);
}

void display_count(const char *url) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        perror("Could not open count file");
        return;
    }

    char line[MAX_URL_LENGTH];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = 0;  // Remove newline character
        if (strcmp(line, url) == 0) {
            count++;
        }
    }
    
    fclose(file);
    
    if (count > 0) {
        printf("The URL '%s' has been visited %d times.\n", url, count);
    } else {
        printf("The URL '%s' has not been visited yet.\n", url);
    }
}

void reset_count() {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Could not reset count file");
    } else {
        fclose(file);
    }
}