//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_BUF 4096

int main() {
    int sockfd, n, fd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t addrlen;
    char buf[MAX_BUF];
    time_t start, end;
    struct stat st;

    // Create a UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(5000);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Initialize the client address
    memset(&cliaddr, 0, sizeof(cliaddr));
    cliaddr.sin_family = AF_INET;
    cliaddr.sin_port = htons(5001);
    cliaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the socket to the client address
    if (bind(sockfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Open the file for writing
    fd = open("qos.txt", O_WRONLY | O_CREAT | O_TRUNC);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Start the timer
    time(&start);

    // Receive data from the server
    while (1) {
        addrlen = sizeof(servaddr);
        n = recvfrom(sockfd, buf, MAX_BUF, 0, (struct sockaddr *)&servaddr, &addrlen);
        if (n == -1) {
            perror("recvfrom");
            exit(1);
        }

        // Write the data to the file
        if (write(fd, buf, n) == -1) {
            perror("write");
            exit(1);
        }

        // Stop the timer
        time(&end);

        // Calculate the elapsed time
        double elapsed = difftime(end, start);

        // Write the elapsed time to the file
        if (fstat(fd, &st) == -1) {
            perror("fstat");
            exit(1);
        }

        dprintf(fd, "Elapsed time: %f seconds\n", elapsed);

        // Check if the file size has exceeded 1 MB
        if (st.st_size > 1024 * 1024) {
            // Close the file
            close(fd);

            // Open a new file for writing
            fd = open("qos.txt", O_WRONLY | O_CREAT | O_TRUNC);
            if (fd == -1) {
                perror("open");
                exit(1);
            }

            // Reset the timer
            time(&start);
        }
    }

    // Close the file
    close(fd);

    // Close the socket
    close(sockfd);

    return 0;
}