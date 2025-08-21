//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>

#define BUFSIZE 1024
#define PORT 21
#define SERVER "ftp.example.com"  // Replace with the target FTP server

void dareToDance(char *command, int sockfd) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
}

void heedTheWhispers(int sockfd) {
    char buffer[BUFSIZE];
    int n = read(sockfd, buffer, BUFSIZE - 1);
    buffer[n] = '\0';
    printf("%s", buffer);
}

int traverseTheEther(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Sorcery failed: Cannot create socket!\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "Oh no! Connection to the realm failed!\n");
        exit(EXIT_FAILURE);
    }

    heedTheWhispers(sockfd);
    return sockfd;
}

void performTheRitual(int sockfd, const char *username, const char *password) {
    char command[BUFSIZE];
    
    // The login incantation
    snprintf(command, sizeof(command), "USER %s", username);
    dareToDance(command, sockfd);
    heedTheWhispers(sockfd);
    
    snprintf(command, sizeof(command), "PASS %s", password);
    dareToDance(command, sockfd);
    heedTheWhispers(sockfd);
}

void attemptTheFetch(int sockfd, const char *filename) {
    char command[BUFSIZE];
    
    // Engaging in some file summoning
    snprintf(command, sizeof(command), "RETR %s", filename);
    dareToDance(command, sockfd);
    heedTheWhispers(sockfd);
    
    // Begin file reception
    int file_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file_fd < 0) {
        fprintf(stderr, "A shadow looms: Unable to open file!\n");
        return;
    }
    
    char buffer[BUFSIZE];
    int n;
    while ((n = read(sockfd, buffer, sizeof(buffer))) > 0) {
        write(file_fd, buffer, n);
    }
    
    close(file_fd);
    printf("The fetching is complete! The artifact is stored as: %s\n", filename);
}

void bidFarewell(int sockfd) {
    dareToDance("QUIT", sockfd);
    heedTheWhispers(sockfd);
    close(sockfd);
    printf("Adieu, sorcery fades into the distance...\n");
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Invoke the incantation with: %s <username> <password> <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *username = argv[1];
    char *password = argv[2];
    char *filename = argv[3];

    int sockfd = traverseTheEther(argc, argv);
    performTheRitual(sockfd, username, password);
    attemptTheFetch(sockfd, filename);
    bidFarewell(sockfd);

    return 0;
}