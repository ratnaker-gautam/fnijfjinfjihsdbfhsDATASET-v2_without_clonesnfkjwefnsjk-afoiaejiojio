//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_pop3_server(const char *server, int *sockfd) {
    struct sockaddr_in serv_addr;

    // Create socket
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        error("ERROR opening socket");
    }

    // Set up the server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) <= 0) {
        error("ERROR invalid address/ Address not supported");
    }

    // Connect to server
    if (connect(*sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR connecting");
    }

    // Print server response
    char buffer[BUFFER_SIZE];
    read(*sockfd, buffer, sizeof(buffer) - 1);
    printf("%s", buffer);
}

void send_command(int sockfd, const char *cmd, char *response) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
    
    // Read server response
    memset(response, 0, BUFFER_SIZE);
    read(sockfd, response, BUFFER_SIZE - 1);
}

void login(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send USER command
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command, response);
    printf("%s", response);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command, response);
    printf("%s", response);
}

void list_messages(int sockfd) {
    char response[BUFFER_SIZE];

    // Send LIST command
    send_command(sockfd, "LIST", response);
    printf("%s", response);
}

void retrieve_message(int sockfd, int msg_number) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send RETR command
    snprintf(command, sizeof(command), "RETR %d", msg_number);
    send_command(sockfd, command, response);
    printf("%s", response);
}

void delete_message(int sockfd, int msg_number) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send DELE command
    snprintf(command, sizeof(command), "DELE %d", msg_number);
    send_command(sockfd, command, response);
    printf("%s", response);
}

void quit(int sockfd) {
    char response[BUFFER_SIZE];

    // Send QUIT command
    send_command(sockfd, "QUIT", response);
    printf("%s", response);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <POP3 server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    
    int sockfd;
    connect_to_pop3_server(server, &sockfd);

    login(sockfd, username, password);

    printf("\nFetching messages...\n");
    list_messages(sockfd);

    int msg_num;
    printf("\nEnter the message number you want to retrieve (or 0 to quit): ");
    scanf("%d", &msg_num);
    
    while (msg_num != 0) {
        retrieve_message(sockfd, msg_num);
        
        printf("\nEnter the message number to delete (or 0 to quit): ");
        scanf("%d", &msg_num);
        if (msg_num != 0) {
            delete_message(sockfd, msg_num);
            printf("Message %d deleted.\n", msg_num);
        }
        
        printf("\nEnter the message number you want to retrieve (or 0 to quit): ");
        scanf("%d", &msg_num);
    }

    quit(sockfd);
    close(sockfd);
    
    return 0;
}