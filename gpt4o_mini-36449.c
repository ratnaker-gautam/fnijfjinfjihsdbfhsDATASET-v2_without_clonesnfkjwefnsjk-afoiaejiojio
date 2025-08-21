//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int connect_to_server(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting to server");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    int bytes;

    snprintf(buffer, sizeof(buffer), "%s\r\n", command);
    write(sockfd, buffer, strlen(buffer));
    
    // Read response
    if ((bytes = read(sockfd, buffer, sizeof(buffer)-1)) < 0) {
        error("ERROR reading from socket");
    }
    buffer[bytes] = '\0';
    printf("%s", buffer);
}

void list_messages(int sockfd) {
    send_command(sockfd, "USER your_username"); // replace with actual username
    send_command(sockfd, "PASS your_password"); // replace with actual password
    send_command(sockfd, "LIST");

    // Read additional lines if required
}

void fetch_message(int sockfd, int msg_num) {
    char command[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "RETR %d", msg_num);
    send_command(sockfd, command);
}

void quit_connection(int sockfd) {
    send_command(sockfd, "QUIT");
    close(sockfd);
}

int main(int argc, char *argv[]) {
    int sockfd;
    int msg_num;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    sockfd = connect_to_server(argv[1]);

    list_messages(sockfd); // Change this to list messages first

    printf("Enter the message number to fetch: ");
    scanf("%d", &msg_num);
    
    fetch_message(sockfd, msg_num);
    
    quit_connection(sockfd);

    return 0;
}