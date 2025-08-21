//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: expert-level
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    int sockfd, port, n, err, i, scan_port, target_port;
    char buf[1024];
    struct sockaddr_in servaddr;

    // Define target host and port
    char target_host[] = "localhost";
    target_port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(IPPROTO_TCP));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 1);

    // Scan for ports
    scan_port = target_port - 1;
    for (i = scan_port; i <= target_port; i++) {
        // Connect to the port
        servaddr.sin_port = htons(i);
        if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == 0) {
            // Send a message to the server
            snprintf(buf, sizeof(buf), "Hello, world!");
            write(sockfd, buf, strlen(buf));

            // Receive a message from the server
            n = read(sockfd, buf, 1024);
            if (n > 0) {
                // Print the message from the server
                printf("Message from server: %s\n", buf);
            }

            // Close the connection
            close(sockfd);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}