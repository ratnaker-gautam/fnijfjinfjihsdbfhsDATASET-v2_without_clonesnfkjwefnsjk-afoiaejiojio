//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFFER_SIZE 4096

void clean_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void perform_http_get(const char *hostname, const char *path) {
    struct sockaddr_in server_address;
    int sock;
    char buffer[BUFFER_SIZE];

    // Create a cheerful socket!
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Oops! Could not create socket! :(");
        return;
    }
    printf("Yay! Socket created successfully! :) \n");

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr(hostname);

    // Let's cheerfully connect to the server!
    if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Oh no! Connection failed! :(");
        close(sock);
        return;
    }
    printf("Connected to %s on port %d! Hooray! :D\n", hostname, PORT);

    // Crafting the GET request with lots of love!
    snprintf(buffer, BUFFER_SIZE,
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Connection: close\r\n"
        "\r\n",
        path, hostname);

    // Sending the delightful request!
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("Oops! Sending request failed! :(");
        close(sock);
        return;
    }
    printf("Request sent! Let's wait for the response! :)\n");

    // Clear the buffer to fill with the response!
    clean_buffer(buffer, BUFFER_SIZE);

    // Read the response with excitement!
    printf("Reading the response:\n");
    while (recv(sock, buffer, BUFFER_SIZE - 1, 0) > 0) {
        // Print the happy response!
        printf("%s", buffer);
        clean_buffer(buffer, BUFFER_SIZE);
    }

    printf("\nYay! All done! Closing the connection. :D\n");
    close(sock);
}

int main() {
    char hostname[100];
    char path[100];

    printf("Welcome to our cheerful HTTP Client! :)\n");
    printf("Enter the hostname (e.g., 93.184.216.34): ");
    scanf("%99s", hostname);
    printf("What path do you want to GET? (e.g., /): ");
    scanf("%99s", path);

    perform_http_get(hostname, path);

    printf("Thanks for using our delightful HTTP client! Have a splendid day! :D\n");
    return 0;
}