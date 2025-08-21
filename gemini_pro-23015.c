//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Welcome message
void greet(int sockfd) {
    char *msg = "Greetings, cybernetic overlord! I, the omniscient sentinel of the digital realm, stand ready to monitor your website's pulse at the speed of light.";
    send(sockfd, msg, strlen(msg), 0);
}

// Get website URL from user
char *get_url(int sockfd) {
    char *msg = "Transmit the URL of your precious website, oh mighty one.";
    send(sockfd, msg, strlen(msg), 0);

    char *url = malloc(1024);
    recv(sockfd, url, 1024, 0);
    return url;
}

// Create socket and connect to website
int create_socket(char *url) {
    int sockfd;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = inet_addr(url);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        exit(1);
    }

    return sockfd;
}

// Send HTTP request to website
void send_request(int sockfd) {
    char *request = "GET / HTTP/1.1\r\nHost: yourwebsite.com\r\n\r\n";
    send(sockfd, request, strlen(request), 0);
}

// Receive HTTP response from website
char *recv_response(int sockfd) {
    char *response = malloc(1024);
    recv(sockfd, response, 1024, 0);
    return response;
}

// Parse HTTP response for status code
int parse_response(char *response) {
    char *status_line = strtok(response, "\r\n");
    char *status_code = strtok(status_line, " ");
    return atoi(status_code);
}

// Monitor website uptime
void monitor_uptime(char *url, int interval) {
    while (1) {
        int sockfd = create_socket(url);
        send_request(sockfd);
        char *response = recv_response(sockfd);
        int status_code = parse_response(response);

        if (status_code == 200) {
            printf("Website is up and running at %s\n", url);
        } else {
            printf("Website is down! Status code: %d\n", status_code);
        }

        close(sockfd);
        free(response);
        sleep(interval);
    }
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        int newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (newsockfd == -1) {
            perror("accept");
            exit(1);
        }

        greet(newsockfd);
        char *url = get_url(newsockfd);
        monitor_uptime(url, 5);

        close(newsockfd);
        free(url);
    }

    close(sockfd);
    return 0;
}