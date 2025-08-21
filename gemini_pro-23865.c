//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A cheerful QoS monitor that sings a happy tune while watching over your network traffic!

// Helper function to convert an IP address to a string
char *ip_to_string(struct sockaddr_in *addr) {
    static char buf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &addr->sin_addr, buf, sizeof(buf));
    return buf;
}

// The main QoS monitoring function
int main(int argc, char **argv) {
    // Create a socket to listen on
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the QoS monitoring port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Start the QoS monitoring loop
    while (1) {
        // Receive a QoS report from a client
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        char buf[1024];
        int n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&client_addr, &client_addr_len);
        if (n < 0) {
            perror("recvfrom");
            continue;
        }

        // Parse the QoS report
        int jitter = buf[0];
        int delay = buf[1];
        int packet_loss = buf[2];

        // Print a cheerful QoS report
        printf("QoS report from %s: jitter = %d ms, delay = %d ms, packet loss = %d%%\n",
               ip_to_string(&client_addr), jitter, delay, packet_loss);

        // Sing a happy tune!
        printf("La la la, your network is doing great!\n");
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}