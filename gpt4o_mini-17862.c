//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to perform a basic speed test by downloading a file
void speed_test(const char *server_ip, int port) {
    struct timeval start, end;
    long seconds, microseconds;
    char buffer[1024];
    size_t total_bytes = 0;

    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return;
    }

    // Setup server structure
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        return;
    }

    // Start timing
    gettimeofday(&start, NULL);

    // Simulate downloading by reading data from the server
    ssize_t bytes_received;
    while ((bytes_received = read(sockfd, buffer, sizeof(buffer))) > 0) {
        total_bytes += bytes_received;
    }

    // End timing
    gettimeofday(&end, NULL);
    
    // Calculate elapsed time
    seconds  = end.tv_sec  - start.tv_sec;
    microseconds = end.tv_usec - start.tv_usec;
    double elapsed_time = seconds + microseconds / 1e6; // Convert to seconds

    // Calculate speed in Mbps
    double speed_mbps = (total_bytes * 8 / (1024 * 1024)) / elapsed_time;

    printf("Downloaded %zu bytes in %.2f seconds.\n", total_bytes, elapsed_time);
    printf("Your speed: %.2f Mbps\n", speed_mbps);

    // Clean up
    close(sockfd);
}

// Function to display the welcome message
void display_welcome() {
    printf("=========================================\n");
    printf("         Welcome to SpeedFi Test        \n");
    printf("          Unravel Your Bandwidth!       \n");
    printf("=========================================\n");
}

// Function to get user input for server IP and port
void get_user_input(char *server_ip, int *port) {
    printf("Enter the server IP address (default 127.0.0.1): ");
    fgets(server_ip, 35, stdin);
    server_ip[strcspn(server_ip, "\n")] = '\0'; // Remove newline

    if (strlen(server_ip) == 0) {
        strcpy(server_ip, "127.0.0.1");
    }

    printf("Enter the port (default 8080): ");
    char port_input[6];
    fgets(port_input, 6, stdin);
    *port = strlen(port_input) == 0 ? 8080 : atoi(port_input);
}

// MAIN FUNCTION
int main() {
    char server_ip[35];
    int port;

    // Display welcome message
    display_welcome();

    // Get server details from the user
    get_user_input(server_ip, &port);

    // Perform the speed test
    speed_test(server_ip, port);

    // Final Message
    printf("Thank you for testing your connection with SpeedFi. Stay Fast, Stay Connected!\n");
    
    return 0;
}