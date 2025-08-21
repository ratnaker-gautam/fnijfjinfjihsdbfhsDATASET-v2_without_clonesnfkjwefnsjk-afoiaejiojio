//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 256

// Function to get the current timestamp
char* get_current_time() {
    time_t now = time(NULL);
    char *timestamp = malloc(20);
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
    return timestamp;
}

// Function to log an event
void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening log file.\n");
        return;
    }

    char *timestamp = get_current_time();
    fprintf(file, "[%s] %s\n", timestamp, event);
    free(timestamp);
    fclose(file);
}

// Function to simulate file activity
void simulate_file_activity() {
    log_event("File creation started.");
    // Simulating file creation
    sleep(1);
    log_event("File created: myfile.txt");
    
    log_event("File opening started.");
    // Simulating file opening
    sleep(1);
    log_event("File opened: myfile.txt");

    log_event("File reading started.");
    // Simulating file reading
    sleep(1);
    log_event("File read complete: myfile.txt");
    
    log_event("File closing started.");
    // Simulating file closing
    sleep(1);
    log_event("File closed: myfile.txt");
}

// Function to simulate network activity
void simulate_network_activity() {
    log_event("Network connection started.");
    // Simulating network connection
    sleep(1);
    log_event("Connected to 192.168.1.1");
    
    log_event("Sending data started.");
    // Simulating data sending
    sleep(1);
    log_event("Data sent to 192.168.1.1: { payload: 'Hello' }");

    log_event("Receiving data started.");
    // Simulating data receiving
    sleep(1);
    log_event("Data received from 192.168.1.1: { payload: 'Hi' }");
    
    log_event("Network connection closing.");
    // Simulating network close
    sleep(1);
    log_event("Disconnected from 192.168.1.1");
}

// Function to simulate user activity
void simulate_user_activity() {
    log_event("User login started.");
    // Simulating user login
    sleep(1);
    log_event("User logged in: user1");

    log_event("User action started.");
    // Simulating user action
    sleep(1);
    log_event("User performed action: opened dashboard");

    log_event("User logout started.");
    // Simulating user logout
    sleep(1);
    log_event("User logged out: user1");
}

int main() {
    // Clear the log file for new entries
    FILE *file = fopen(LOG_FILE, "w");
    if (file) {
        fclose(file);
    }

    log_event("Event Logger Started.");
    
    simulate_file_activity();
    simulate_network_activity();
    simulate_user_activity();
    
    log_event("Event Logger Stopped.");
    
    return 0;
}