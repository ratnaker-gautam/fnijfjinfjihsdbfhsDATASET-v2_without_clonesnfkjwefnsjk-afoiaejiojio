//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 1024
#define MAX_NUM_LINES 1000

struct log_entry {
    char log[MAX_LOG_LENGTH];
    int line_number;
    struct log_entry *next;
};

struct log_entry *head = NULL;

void add_log(const char *log_line, int line_number) {
    struct log_entry *new_entry = (struct log_entry*)malloc(sizeof(struct log_entry));
    if (new_entry == NULL) {
        fprintf(stderr, "Failed to allocate memory for log entry\n");
        return;
    }
    new_entry->log[0] = '\0';
    strncpy(new_entry->log, log_line, MAX_LOG_LENGTH - 1);
    new_entry->line_number = line_number;
    new_entry->next = NULL;
    
    if (head == NULL) {
        head = new_entry;
    } else {
        struct log_entry *current = head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_entry;
    }
}

void print_logs() {
    struct log_entry *current = head;
    while (current!= NULL) {
        printf("%d: %s\n", current->line_number, current->log);
        current = current->next;
    }
}

void delete_logs() {
    struct log_entry *current = head;
    while (current!= NULL) {
        struct log_entry *next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
}

int main() {
    add_log("This is a log entry", 1);
    add_log("Another log entry", 2);
    add_log("Yet another log entry", 3);
    print_logs();
    delete_logs();
    return 0;
}