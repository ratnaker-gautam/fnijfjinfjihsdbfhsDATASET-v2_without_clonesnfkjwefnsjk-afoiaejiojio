//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_WORDS 100
#define WORD_LENGTH 20

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

Word word_list[MAX_WORDS];

void initialize_word_list() {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        word_list[i].count = 0;
        strcpy(word_list[i].word, "");
    }
}

bool is_word(char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, word_list[i].word) == 0) {
            word_list[i].count++;
            return true;
        }
    }

    int len = strlen(word);
    if (len >= WORD_LENGTH && len < WORD_LENGTH * 2 && isalpha(word[0])) {
        strcpy(word_list[MAX_WORDS - 1].word, word);
        word_list[MAX_WORDS - 1].count = 1;
        return true;
    }

    return false;
}

void process_line(char *line) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        if (is_word(token)) {
            continue;
        }
        printf("Suspicious word: %s\n", token);
        break;
    }
}

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n;

    initialize_word_list();

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR binding");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Waiting for incoming connections...\n");

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        bzero(buffer, BUFFER_SIZE);
        n = read(newsockfd, buffer, BUFFER_SIZE);

        printf("Received message: %s\n", buffer);
        process_line(strtok(buffer, "\n"));

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}