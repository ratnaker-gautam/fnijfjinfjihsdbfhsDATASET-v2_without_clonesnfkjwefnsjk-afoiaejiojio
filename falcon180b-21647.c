//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_NUMBER 80
#define BUFFER_SIZE 1024

// Function to log the incoming request
void log_request(char* request) {
    printf("Incoming request: %s\n", request);
}

// Function to block a request
void block_request(char* request) {
    printf("Request blocked: %s\n", request);
}

// Function to allow a request
void allow_request(char* request) {
    printf("Request allowed: %s\n", request);
}

// Function to parse the request and determine if it should be allowed or blocked
int parse_request(char* request) {
    if (strstr(request, "Romeo")!= NULL) {
        log_request(request);
        allow_request(request);
    } else if (strstr(request, "Juliet")!= NULL) {
        log_request(request);
        allow_request(request);
    } else {
        log_request(request);
        block_request(request);
    }
    return 0;
}

int main() {
    char buffer[BUFFER_SIZE];

    // Initialize the firewall
    printf("Initializing firewall...\n");
    printf("Firewall initialized.\n");

    // Start listening for incoming requests
    printf("Starting to listen for incoming requests...\n");
    while (1) {
        // Receive a request
        memset(buffer, 0, BUFFER_SIZE);
        recv(0, buffer, BUFFER_SIZE, 0);

        // Parse the request
        parse_request(buffer);
    }

    return 0;
}