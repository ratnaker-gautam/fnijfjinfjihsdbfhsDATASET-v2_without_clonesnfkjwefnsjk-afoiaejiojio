//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT 21

// Function prototypes
void split_url(const char *url, char *host, char *path);
void connect_to_ftp_server(int *sockfd, const char *host);
void authenticate_ftp_client(int sockfd, const char *username, const char *password);
void list_files(int sockfd);
void download_file(int sockfd, const char *filename);
void close_connection(int sockfd);
void handle_error(const char *message);

int main() {
    char url[256], host[128], path[128];
    char username[128], password[128];
    int sockfd;

    printf("Welcome to the FTP Client, my dear Watson. Please enter the FTP URL (e.g., ftp://username:password@host/path): ");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = 0; // Removing newline character

    // Extract host and path from the URL
    split_url(url, host, path);

    printf("Please provide your FTP username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Now, if you would, your FTP password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    // Connect to the FTP server
    connect_to_ftp_server(&sockfd, host);

    // Authenticate with the provided credentials
    authenticate_ftp_client(sockfd, username, password);

    // List files in the directory
    list_files(sockfd);

    // Download an intriguing file of your choice
    printf("Enter the filename you wish to download: ");
    char filename[128];
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;
    download_file(sockfd, filename);

    // Close the connection
    close_connection(sockfd);
    printf("The case is closed, Watson. Until next time!\n");

    return 0;
}

// Function to split the FTP URL into host and path
void split_url(const char *url, char *host, char *path) {
    char *user_info = strstr(url, "://");
    if (user_info) user_info += 3; // Move past "ftp://"
    else handle_error("Invalid URL format.");

    char *at_sign = strchr(user_info, '@');
    if (at_sign) {
        strncpy(host, at_sign + 1, 128);
        *at_sign = '\0'; // Split user_info and host
    } else {
        handle_error("Missing user information.");
    }

    char *slash = strchr(host, '/');
    if (slash) {
        *slash = '\0'; // Terminate the host
        strncpy(path, slash + 1, 128);
    } else {
        strcpy(path, ""); // Default path to root if not specified
    }
}

// Function to connect to the FTP server
void connect_to_ftp_server(int *sockfd, const char *host) {
    struct sockaddr_in server_address;
    struct hostent *server;

    if ((server = gethostbyname(host)) == NULL) {
        handle_error("Could not resolve hostname.");
    }

    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) handle_error("Error opening socket.");

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    memcpy(&server_address.sin_addr.s_addr, server->h_addr, server->h_length);

    if (connect(*sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        handle_error("Connection failed.");
    }

    printf("Connected to the FTP server at %s.\n", host);
}

// Function to authenticate the FTP client
void authenticate_ftp_client(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);

    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);
}

// Function to list files in the directory
void list_files(int sockfd) {
    char buffer[BUFFER_SIZE];

    send(sockfd, "PASV\r\n", 6, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);

    printf("Listing files... (This is fictitious as we didn't implement PASV handling)");
}

// Function to download a file
void download_file(int sockfd, const char *filename) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "RETR %s\r\n", filename);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);

    printf("Downloading... (This is fictitious as the actual transfer hasn't been implemented)\n");
}

// Function to close the connection
void close_connection(int sockfd) {
    send(sockfd, "QUIT\r\n", 6, 0);
    close(sockfd);
}

// Function to handle errors
void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}