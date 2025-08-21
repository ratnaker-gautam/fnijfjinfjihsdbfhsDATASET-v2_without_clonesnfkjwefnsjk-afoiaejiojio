//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 80  // Standard HTTP port
#define BUFFER_SIZE 1024

void check_website(const char *hostname) {
    int sock;
    struct sockaddr_in server_addr;
    char request[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return;
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname); // Convert hostname to IP

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Website is DOWN 😢 (Unable to connect to %s)\n", hostname);
        close(sock);
        return;
    }

    // Send HTTP GET request
    snprintf(request, sizeof(request), "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", hostname);
    send(sock, request, strlen(request), 0);

    // Read the response
    recv(sock, response, sizeof(response) - 1, 0);
    response[BUFFER_SIZE - 1] = '\0'; // Null terminate

    // Check if response is not empty
    if (strlen(response) > 0) {
        printf("Website is UP! 🎉 (Response Received from %s)\n", hostname);
    } else {
        printf("Website is DOWN 😢 (No response from %s)\n", hostname);
    }

    // Close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *hostname = argv[1];
    printf("Welcome to the Website Uptime Monitor! 🌐\n");
    printf("Checking the status of: %s\n", hostname);

    // Monitor the website every 10 seconds
    while (1) {
        check_website(hostname);
        printf("Waiting for 10 seconds before the next check...\n");
        sleep(10);
    }

    return EXIT_SUCCESS;
}