//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 143
#define MAX_MSG_SIZE 10000

void imap_connect(char *host, int port) {
    struct sockaddr_in server_addr;
    int sockfd;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to IMAP server on %s:%d\n", host, port);
}

void imap_disconnect(int sockfd) {
    if (close(sockfd) < 0) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }

    printf("Disconnected from IMAP server\n");
}

void imap_login(int sockfd, char *username, char *password) {
    char command[100];
    strcpy(command, "LOGIN ");
    strcat(command, username);
    strcat(command, " ");
    strcat(command, password);
    if (write(sockfd, command, strlen(command)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    printf("Logging in to IMAP server...\n");
    if (read(sockfd, command, 100) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Login response: %s\n", command);
}

void imap_select(int sockfd, char *mailbox) {
    char command[100];
    strcpy(command, "SELECT ");
    strcat(command, mailbox);
    if (write(sockfd, command, strlen(command)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    printf("Selecting mailbox: %s\n", mailbox);
    if (read(sockfd, command, 100) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Select response: %s\n", command);
}

void imap_list(int sockfd) {
    char command[100];
    strcpy(command, "LIST");
    if (write(sockfd, command, strlen(command)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    printf("Listing mailboxes...\n");
    if (read(sockfd, command, 100) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("List response: %s\n", command);
}

void imap_fetch(int sockfd, char *uid, char *mailbox, char *fetch_type, char *fetch_flags, char *fetch_data) {
    char command[100];
    strcpy(command, "FETCH ");
    strcat(command, uid);
    strcat(command, " ");
    strcat(command, mailbox);
    strcat(command, " (FLAGS ");
    strcat(command, fetch_flags);
    strcat(command, " INTERNALDATE ");
    strcat(command, fetch_data);
    strcat(command, ")");
    if (write(sockfd, command, strlen(command)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    printf("Fetching message %s from mailbox %s with flags %s and data %s...\n", uid, mailbox, fetch_flags, fetch_data);
    if (read(sockfd, command, 100) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Fetch response: %s\n", command);
}

int main() {
    char username[100], password[100], mailbox[100];
    int sockfd, port, result;

    imap_connect("imap.example.com", PORT);
    imap_login(sockfd, username, password);
    imap_select(sockfd, mailbox);
    imap_list(sockfd);

    printf("Enter message UID to fetch: ");
    scanf("%s", mailbox);

    imap_fetch(sockfd, mailbox, mailbox, "\\Deleted", "(FLAGS \\Deleted \\Seen)", "123456789");

    imap_disconnect(sockfd);

    return 0;
}