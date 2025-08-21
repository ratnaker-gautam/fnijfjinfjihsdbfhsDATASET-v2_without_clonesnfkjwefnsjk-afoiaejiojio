//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

void report_the_case(const char *message) {
    printf("Sherlock Holmes: %s\n", message);
}

void establish_connection(const char *ip_address, int port, int *sockfd) {
    struct sockaddr_in server_address;
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (*sockfd < 0) {
        report_the_case("The case of the missing socket failed.");
        exit(EXIT_FAILURE);
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    inet_pton(AF_INET, ip_address, &server_address.sin_addr);

    if (connect(*sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        report_the_case("Alas! Failed to connect to the dastardly FTP server.");
        exit(EXIT_FAILURE);
    }

    report_the_case("Connection established with the FTP server. A curious start!");
}

void login_to_ftp_server(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    report_the_case(buffer);  // Report response for user

    snprintf(buffer, sizeof(buffer), "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    report_the_case(buffer);  // Report response for password
}

void retrieve_file(int sockfd, const char *filename) {
    char buffer[BUFFER_SIZE];

    snprintf(buffer, sizeof(buffer), "RETR %s\r\n", filename);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    report_the_case(buffer);  // Report RETR response

    FILE *file = fopen(filename, "wb");
    if (!file) {
        report_the_case("It seems we could not open the file for writing.");
        return;
    }

    ssize_t bytes_received;
    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        fwrite(buffer, 1, bytes_received, file);
    }
    
    fclose(file);
    report_the_case("The file has been retrieved. A very satisfactory conclusion!");
}

void list_files(int sockfd) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "LIST\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    report_the_case(buffer);  // Show LIST response
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        report_the_case("Oh dear! You must provide the IP, username, and password for this venture.");
        return 1;
    }

    const char *ip_address = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    
    int sockfd;
    establish_connection(ip_address, SERVER_PORT, &sockfd);
    login_to_ftp_server(sockfd, username, password);
    list_files(sockfd);
    retrieve_file(sockfd, "sample.txt");  // Change to the name of a valid file on the server

    close(sockfd);
    report_the_case("The case is closed! Until our next adventure...");

    return 0;
}