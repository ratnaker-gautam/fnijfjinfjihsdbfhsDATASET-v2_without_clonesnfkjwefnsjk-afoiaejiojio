//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_RESPONSE_SIZE 4096
#define MAX_URL_SIZE 2048
#define DEFAULT_PORT 80

typedef struct {
    char method[10];
    char url[MAX_URL_SIZE];
    char headers[1024];
    char body[1024];
} HttpRequest;

typedef struct {
    char *response;
    size_t length;
} HttpResponse;

char* construct_http_request(HttpRequest *request) {
    char *http_request = malloc(2048);
    snprintf(http_request, 2048, "%s %s HTTP/1.1\r\n%s\r\n\r\n%s",
             request->method, request->url, request->headers, request->body);
    return http_request;
}

HttpResponse send_http_request(HttpRequest *request) {
    HttpResponse response;
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_RESPONSE_SIZE];

    // Initialize response
    response.response = malloc(MAX_RESPONSE_SIZE);
    response.length = 0;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(DEFAULT_PORT);
    inet_pton(AF_INET, "93.184.216.34", &server_addr.sin_addr); // Example: www.example.com

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Construct HTTP request
    char *http_request = construct_http_request(request);
    send(sockfd, http_request, strlen(http_request), 0);

    // Receive server response
    ssize_t bytes_received;
    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        strcat(response.response, buffer);
        response.length += bytes_received;
    }

    // close the socket
    close(sockfd);
    free(http_request);
    
    return response;
}

void free_http_response(HttpResponse *response) {
    free(response->response);
    response->length = 0;
}

int main() {
    // Initialize HTTP Request
    HttpRequest request;
    strcpy(request.method, "GET");
    strcpy(request.url, "/");
    strcpy(request.headers, "Host: www.example.com\r\nUser-Agent: SimpleHttpClient/1.0");

    // Send HTTP request and receive response
    HttpResponse response = send_http_request(&request);

    // Print out the response
    printf("Response Length: %zu bytes\n", response.length);
    printf("Response:\n%s\n", response.response);

    // Free allocated resources
    free_http_response(&response);

    return 0;
}