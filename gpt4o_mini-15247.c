//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: interoperable
#include <stdio.h> // Standard input/output
#include <string.h> // String manipulation
#include <stdlib.h> // Memory allocation and conversion
#include <unistd.h> // UNIX standard function definitions
#include <arpa/inet.h> // Structures for internet domain addresses
#include <netinet/in.h> // Internet address family
#include <time.h> // For time functions

#define PORT 80 // HTTP port
#define BUFFER_SIZE 1024 // Buffer size for messages
#define TIMEOUT 2 // Timeout for connect attempts

// Function to check the website's uptime
int check_website(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;
    char request[BUFFER_SIZE], response[BUFFER_SIZE];
    fd_set read_fds;
    struct timeval tv;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        close(sockfd);
        return 0; // Website is down
    }

    // Prepare and send the HTTP GET request
    snprintf(request, sizeof(request), "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", hostname);
    send(sockfd, request, strlen(request), 0);

    // Set the timeout for reading
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;

    // Clear the set and add the socket to the set
    FD_ZERO(&read_fds);
    FD_SET(sockfd, &read_fds);

    // Wait for data to be available on the socket
    if (select(sockfd + 1, &read_fds, NULL, NULL, &tv) > 0) {
        // Read the server response
        recv(sockfd, response, sizeof(response) - 1, 0);
        printf("Response received from %s: %s\n", hostname, response);
    } else {
        printf("No response from %s, website might be down.\n", hostname);
        close(sockfd);
        return 0; // Website is down
    }

    // Close the socket
    close(sockfd);
    return 1; // Website is up
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hostname1> <hostname2> ... <hostnameN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    while (1) {
        printf("Checking website statuses...\n");
        for (int i = 1; i < argc; i++) {
            int status = check_website(argv[i]);
            if (status > 0) {
                printf("Website %s is UP\n", argv[i]);
            } else {
                printf("Website %s is DOWN\n", argv[i]);
            }
        }
        sleep(10); // Wait for 10 seconds before the next check
    }

    return EXIT_SUCCESS;
}