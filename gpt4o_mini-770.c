//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <errno.h>

#define MAX_LOG_ENTRIES 100
#define IDENTITY_SIZE 50
#define TIMESTAMP_SIZE 20
#define MAX_ALERTS 10

typedef struct {
    char identity[IDENTITY_SIZE];
    char timestamp[TIMESTAMP_SIZE];
    char description[256];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} LogDatabase;

LogDatabase logDB;

pthread_mutex_t db_lock;

void initLogDatabase() {
    logDB.count = 0;
}

void logEvent(const char* identity, const char* description) {
    if (logDB.count >= MAX_LOG_ENTRIES) {
        printf("Log database is full!\n");
        return;
    }
    
    pthread_mutex_lock(&db_lock);
    
    strncpy(logDB.entries[logDB.count].identity, identity, IDENTITY_SIZE);
    time_t now = time(NULL);
    strftime(logDB.entries[logDB.count].timestamp, TIMESTAMP_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(logDB.entries[logDB.count].description, description, 256);
    logDB.count++;

    pthread_mutex_unlock(&db_lock);
}

void printLogs() {
    pthread_mutex_lock(&db_lock);
    
    printf("=== Intrusion Detection Logs ===\n");
    for (int i = 0; i < logDB.count; i++) {
        printf("[%s] %s: %s\n", logDB.entries[i].timestamp,
               logDB.entries[i].identity, logDB.entries[i].description);
    }
    
    pthread_mutex_unlock(&db_lock);
}

void *monitorNetworkTraffic(void *arg) {
    char *identities[] = {"UserA", "UserB", "UserC", "UserD", "UserE"};
    char *alerts[] = {
        "Multiple failed logins",
        "Unusual file access detected",
        "Unauthorized access attempt",
        "Large data transfer detected",
        "Malware detected on system"
    };

    while (1) {
        sleep(rand() % 5 + 1);  // Simulate random intervals of network traffic
        int identity_index = rand() % 5;
        int alert_index = rand() % 5;
        
        logEvent(identities[identity_index], alerts[alert_index]);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&db_lock, NULL); 
    initLogDatabase();

    pthread_t traffic_monitor_thread;
    if (pthread_create(&traffic_monitor_thread, NULL, monitorNetworkTraffic, NULL) != 0) {
        perror("Failed to create monitoring thread");
        return 1;
    }
    
    char command[10];
    while (1) {
        printf("Enter 'log' to view logs or 'exit' to quit: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "log") == 0) {
            printLogs();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    pthread_cancel(traffic_monitor_thread);
    pthread_mutex_destroy(&db_lock);
    return 0;
}