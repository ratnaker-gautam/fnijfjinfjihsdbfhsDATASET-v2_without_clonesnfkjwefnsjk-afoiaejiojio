//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <time.h>

// Define the file permissions for the log file
#define FILE_PERMISSIONS 0644

// Define the maximum size of the log file
#define MAX_LOG_SIZE 1024000

// Define the maximum number of lines in the log file
#define MAX_LOG_LINES 10000

// Define the maximum length of a line in the log file
#define MAX_LOG_LINE_LENGTH 1024

// Define the list of known attacks
char *known_attacks[] = {
    "ssh_brute_force",
    "sql_injection",
    "csrf",
    "xss",
    "ddos"
};

// Define the list of known attackers
char *known_attackers[] = {
    "127.0.0.1",
    "192.168.1.1",
    "10.0.0.1",
    "172.16.0.1",
    "8.8.8.8"
};

// Define the list of known victims
char *known_victims[] = {
    "example.com",
    "google.com",
    "facebook.com",
    "amazon.com",
    "microsoft.com"
};

// Define the list of known events
char *known_events[] = {
    "login_failure",
    "sql_query",
    "csrf_attempt",
    "xss_attempt",
    "ddos_attack"
};

// Define the list of known outcomes
char *known_outcomes[] = {
    "success",
    "failure",
    "blocked"
};

// Define the structure of a log entry
typedef struct log_entry {
    time_t timestamp;
    char *attacker;
    char *victim;
    char *event;
    char *outcome;
} log_entry;

// Define the function to initialize the log file
void init_log_file() {
    // Open the log file
    int fd = open("log.txt", O_WRONLY | O_CREAT | O_TRUNC, FILE_PERMISSIONS);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Write the header to the log file
    char *header = "timestamp,attacker,victim,event,outcome\n";
    write(fd, header, strlen(header));

    // Close the log file
    close(fd);
}

// Define the function to log an event
void log_event(log_entry *entry) {
    // Open the log file
    int fd = open("log.txt", O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Write the log entry to the file
    char *line = malloc(MAX_LOG_LINE_LENGTH);
    snprintf(line, MAX_LOG_LINE_LENGTH, "%ld,%s,%s,%s,%s\n", entry->timestamp, entry->attacker, entry->victim, entry->event, entry->outcome);
    write(fd, line, strlen(line));

    // Close the log file
    close(fd);
}

// Define the function to check if an event is an attack
int is_attack(log_entry *entry) {
    // Check if the attacker is known
    for (int i = 0; i < sizeof(known_attackers) / sizeof(char *); i++) {
        if (strcmp(entry->attacker, known_attackers[i]) == 0) {
            return 1;
        }
    }

    // Check if the victim is known
    for (int i = 0; i < sizeof(known_victims) / sizeof(char *); i++) {
        if (strcmp(entry->victim, known_victims[i]) == 0) {
            return 1;
        }
    }

    // Check if the event is known
    for (int i = 0; i < sizeof(known_events) / sizeof(char *); i++) {
        if (strcmp(entry->event, known_events[i]) == 0) {
            return 1;
        }
    }

    // Check if the outcome is known
    for (int i = 0; i < sizeof(known_outcomes) / sizeof(char *); i++) {
        if (strcmp(entry->outcome, known_outcomes[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Define the function to handle an attack
void handle_attack(log_entry *entry) {
    // Print the attack to the console
    printf("Attack detected:\n");
    printf("  Timestamp: %ld\n", entry->timestamp);
    printf("  Attacker: %s\n", entry->attacker);
    printf("  Victim: %s\n", entry->victim);
    printf("  Event: %s\n", entry->event);
    printf("  Outcome: %s\n", entry->outcome);

    // Block the attacker
    system("iptables -I INPUT -s entry->attacker -j DROP");

    // Notify the victim
    system("mail -s \"Attack detected\" victim@example.com < log.txt");
}

// Define the function to monitor the log file
void monitor_log_file() {
    // Open the log file
    int fd = open("log.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read the log file line by line
    char *line = malloc(MAX_LOG_LINE_LENGTH);
    while (fgets(line, MAX_LOG_LINE_LENGTH, fd)) {
        // Parse the log line
        log_entry entry;
        sscanf(line, "%ld,%s,%s,%s,%s", &entry.timestamp, entry.attacker, entry.victim, entry.event, entry.outcome);

        // Check if the event is an attack
        if (is_attack(&entry)) {
            // Handle the attack
            handle_attack(&entry);
        }
    }

    // Close the log file
    close(fd);

    // Recursively call the function to monitor the log file again
    monitor_log_file();
}

// Define the main function
int main() {
    // Initialize the log file
    init_log_file();

    // Monitor the log file
    monitor_log_file();

    return 0;
}