//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Function to check if a website is up
int check_website(char *hostname) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return -1;
    }

    // Set up the server address
    portno = 80;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        return -1;
    }

    // Send a GET request to the server
    strcpy(buffer, "GET / HTTP/1.1\r\nHost: ");
    strcat(buffer, hostname);
    strcat(buffer, "\r\n\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("ERROR writing to socket");
        return -1;
    }

    // Read the response from the server
    n = read(sockfd, buffer, 255);
    if (n < 0) {
        perror("ERROR reading from socket");
        return -1;
    }

    // Check if the response is a 200 OK
    if (strncmp(buffer, "HTTP/1.1 200 OK", 15) == 0) {
        return 1;
    } else {
        return 0;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

// Function to recursively check a website's uptime
int check_website_uptime(char *hostname, int interval) {
    // Check if the website is up
    int is_up = check_website(hostname);

    // Print the website's status
    printf("%s is %s\n", hostname, is_up ? "up" : "down");

    // Recursively check the website's uptime after the specified interval
    if (is_up) {
        check_website_uptime(hostname, interval);
    } else {
        printf("ERROR: Website is down. Retrying in %d seconds\n", interval);
        sleep(interval);
        check_website_uptime(hostname, interval);
    }

    return 0;
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a hostname
    if (argc < 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return -1;
    }

    // Check the website's uptime every 60 seconds
    check_website_uptime(argv[1], 60);

    return 0;
}