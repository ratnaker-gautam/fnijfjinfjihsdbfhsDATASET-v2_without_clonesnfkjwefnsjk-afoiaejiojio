//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Custom header for intrusion detection
struct intrusion_detection {
    uint32_t signature; // Unique signature for this intrusion
    uint32_t severity; // Severity of the intrusion (0-10)
    char description[256]; // Description of the intrusion
};

// Function to handle incoming connections
void handle_connection(int sockfd) {
    // Receive the data from the client
    char buffer[1024];
    int n = recv(sockfd, buffer, sizeof(buffer), 0);

    // Check if the data is valid
    if (n < 0) {
        perror("recv");
        return;
    }

    // Parse the data
    struct intrusion_detection intrusion;
    memcpy(&intrusion, buffer, sizeof(intrusion));

    // Check if the signature is valid
    if (intrusion.signature != 0xDEADBEEF) {
        printf("Invalid signature\n");
        return;
    }

    // Check if the severity is valid
    if (intrusion.severity < 0 || intrusion.severity > 10) {
        printf("Invalid severity\n");
        return;
    }

    // Print the intrusion information
    printf("Intrusion detected:\n");
    printf("  Signature: %08x\n", intrusion.signature);
    printf("  Severity: %d\n", intrusion.severity);
    printf("  Description: %s\n", intrusion.description);

    // Respond to the client
    char response[] = "Intrusion detected";
    send(sockfd, response, strlen(response), 0);
}

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(6666);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Accept incoming connections
    while (1) {
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Handle the connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_connection, (void *)newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}