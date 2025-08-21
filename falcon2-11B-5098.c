//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 512

int main() {
    // Function to ping a remote host
    int ping_remote_host(const char* hostname, int timeout) {
        int sockfd, retval;
        struct sockaddr_in serv_addr;
        struct hostent *server;
        struct timeval tv;
        char buffer[MAX_BUFFER_SIZE];

        // Create a socket
        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            perror("ERROR opening socket");
            return -1;
        }

        // Resolve the hostname to IP address
        server = gethostbyname(hostname);
        if (server == NULL) {
            perror("ERROR, no such host");
            return -1;
        }

        // Fill the sockaddr_in structure with the IP address and port number
        memset((char*) &serv_addr, '\0', sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
        serv_addr.sin_port = htons(80);

        // Set up the send buffer
        tv.tv_sec = timeout;
        tv.tv_usec = 0;

        // Send the SYN packet
        if ((retval = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr))) < 0) {
            perror("ERROR connecting");
            return -1;
        }

        // Send the SYN-ACK packet
        memset(buffer, 0, MAX_BUFFER_SIZE);
        strcpy(buffer, "GET / HTTP/1.1\r\nHost: ");
        strcat(buffer, hostname);
        strcat(buffer, "\r\n\r\n");

        if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
            perror("ERROR sending SYN-ACK packet");
            return -1;
        }

        // Receive the ACK packet
        if (recv(sockfd, buffer, MAX_BUFFER_SIZE, 0) < 0) {
            perror("ERROR receiving ACK packet");
            return -1;
        }

        // Close the socket
        close(sockfd);

        return 0;
    }

    // Test the ping_remote_host function
    int main_test() {
        int retval;
        const char* hostname = "www.google.com";
        int timeout = 5;

        retval = ping_remote_host(hostname, timeout);
        if (retval == 0) {
            printf("Successfully pinged %s with RTT: %d ms\n", hostname, retval);
        } else {
            printf("Ping failed for %s\n", hostname);
        }

        return 0;
    }

    int main() {
        main_test();

        return 0;
    }
}