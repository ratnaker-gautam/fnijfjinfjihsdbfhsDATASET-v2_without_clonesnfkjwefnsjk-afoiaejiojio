//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFFER_SIZE 1024

void print_welcome_message() {
    printf("✨ Welcome to the Happy HTTP Client! ✨\n");
    printf("Let's connect to the web and fetch some data! 🌐\n");
}

void handle_connection_error(int connection_result) {
    if (connection_result < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }
}

void fetch_and_display_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    printf("📮 Sending HTTP GET request...\n");

    const char *http_request = "GET / HTTP/1.1\r\nHost: example.com\r\nConnection: close\r\n\r\n";
    send(sockfd, http_request, strlen(http_request), 0);

    printf("🌈 Reading server response...\n");
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes_received <= 0) {
            break; // No more data or an error occurred
        }

        printf("%s", buffer);
    }
    printf("\n☁️ Response fetched successfully! ☁️\n");
}

int main() {
    print_welcome_message();

    const char *hostname = "example.com"; // Change to any URL you want to test
    struct sockaddr_in server_addr;
    int sockfd;

    printf("🌼 Connecting to %s...\n", hostname);
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    handle_connection_error(sockfd);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Example IP for example.com

    int connection_result = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    handle_connection_error(connection_result);

    fetch_and_display_response(sockfd);

    printf("😊 Closing the connection...\n");
    close(sockfd);
    printf("🎉 Goodbye! Have a great day! 🎉\n");

    return 0;
}