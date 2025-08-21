//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024
#define MAX_LOG_ENTRIES 100

typedef struct {
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int log_index = 0;

void write_to_file(char* filename, LogEntry entry) {
    FILE* file;
    file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error: could not write to file\n");
        return;
    }
    fprintf(file, "%s\t%s\n", entry.message, ctime(&entry.timestamp));
    fclose(file);
}

void log_message(char* message) {
    if (log_index >= MAX_LOG_ENTRIES) {
        printf("Error: log is full\n");
        return;
    }
    strncpy(log[log_index].message, message, MAX_LOG_SIZE);
    log[log_index].timestamp = time(NULL);
    write_to_file("event_log.txt", log[log_index]);
    log_index++;
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);
    setbuf(stderr, NULL);

    while (1) {
        char message[MAX_LOG_SIZE];
        printf("Enter a message to log: ");
        fgets(message, MAX_LOG_SIZE, stdin);
        message[strcspn(message, "\n")] = '\0';
        log_message(message);
    }

    return 0;
}