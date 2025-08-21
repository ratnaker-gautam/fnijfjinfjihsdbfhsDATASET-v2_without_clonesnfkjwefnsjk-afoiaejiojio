//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <time.h>

#define LOG_FILE "system_usage.log"
#define INTERVAL 5 // seconds

void *log_system_usage(void *arg) {
    FILE *file;
    struct sysinfo info;
    char buffer[256];
    time_t current_time;
    
    // Open log file
    file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        return NULL;
    }

    while (1) {
        // Get system resource information
        if (sysinfo(&info) == -1) {
            perror("sysinfo");
            break;
        }

        // Get current time
        current_time = time(NULL);
        
        // Prepare the log entry
        snprintf(buffer, sizeof(buffer), 
                 "Timestamp: %sCPU Usage: %ld%%, Free RAM: %ld MB\n",
                 ctime(&current_time),
                 (info.loads[0] / (double)(1<<16)) * 100,
                 info.freeram / (1024 * 1024));
        
        // Log to file
        fprintf(file, "%s", buffer);
        fflush(file);  // Ensure it writes to file immediately
        
        // Sleep for the specified interval
        sleep(INTERVAL);
    }

    fclose(file);
    return NULL;
}

int main() {
    pthread_t log_thread;

    // Create a separate thread to log system usage
    if (pthread_create(&log_thread, NULL, log_system_usage, NULL) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Main thread can perform other tasks here
    char command[100];
    printf("Enter 'exit' to quit the program.\n");
    while (1) {
        printf("Command> ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character from command
        command[strcspn(command, "\n")] = 0; 
        
        if (strcmp(command, "exit") == 0) {
            printf("Exiting the program...\n");
            break;
        } else {
            printf("Unknown command: '%s'\n", command);
        }
    }

    // Wait for the logging thread to finish (not necessary due to infinite loop but for cleanup)
    pthread_cancel(log_thread);
    pthread_join(log_thread, NULL);

    return EXIT_SUCCESS;
}