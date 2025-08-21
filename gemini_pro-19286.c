//GEMINI-pro DATASET v1.0 Category: Networking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The Watchtower broadcasts a message to all survivors.
int broadcast_message(char *message, int port) {
    int sockfd;
    struct sockaddr_in broadcast_addr;

    // Create a UDP socket.
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Set the broadcast option.
    int on = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &on, sizeof(on)) < 0) {
        perror("setsockopt");
        close(sockfd);
        return -1;
    }

    // Set the destination address.
    memset(&broadcast_addr, 0, sizeof(broadcast_addr));
    broadcast_addr.sin_family = AF_INET;
    broadcast_addr.sin_addr.s_addr = inet_addr("255.255.255.255");
    broadcast_addr.sin_port = htons(port);

    // Send the message.
    if (sendto(sockfd, message, strlen(message), 0, (struct sockaddr *) &broadcast_addr, sizeof(broadcast_addr)) < 0) {
        perror("sendto");
        close(sockfd);
        return -1;
    }

    // Close the socket.
    close(sockfd);

    return 0;
}

// Scavengers listen for messages from the Watchtower.
int listen_for_messages(int port) {
    int sockfd;
    struct sockaddr_in listen_addr;

    // Create a UDP socket.
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Set the listen address.
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    listen_addr.sin_port = htons(port);

    // Bind the socket to the listen address.
    if (bind(sockfd, (struct sockaddr *) &listen_addr, sizeof(listen_addr)) < 0) {
        perror("bind");
        close(sockfd);
        return -1;
    }

    // Listen for messages.
    char buffer[1024];
    while (1) {
        int addrlen = sizeof(listen_addr);
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &listen_addr, &addrlen);
        if (n < 0) {
            perror("recvfrom");
            close(sockfd);
            return -1;
        }

        // Print the message.
        printf("%s: %s\n", inet_ntoa(listen_addr.sin_addr), buffer);
    }

    // Close the socket.
    close(sockfd);

    return 0;
}

int main() {
    // Start the Watchtower.
    if (fork() == 0) {
        while (1) {
            // Broadcast a message every minute.
            char message[1024];
            snprintf(message, sizeof(message), "Survivors, stay vigilant! The raiders are approaching from the west.");
            broadcast_message(message, 5555);
            sleep(60);
        }
    }

    // Start the Scavengers.
    if (fork() == 0) {
        listen_for_messages(5555);
    }

    // Wait for the Watchtower and Scavengers to finish.
    wait(NULL);
    wait(NULL);

    return 0;
}