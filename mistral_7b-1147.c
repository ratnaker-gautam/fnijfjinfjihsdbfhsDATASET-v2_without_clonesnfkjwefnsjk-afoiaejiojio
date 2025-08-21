//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX_BUFFER_SIZE 1024
#define PORT 8080
#define WORD_LENGTH 5
#define THRESHOLD 5
#define TABLE_SIZE 10000

typedef struct {
    char word[WORD_LENGTH];
    int count;
} word_t;

void init_table(word_t *table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].count = 0;
        strcpy(table[i].word, "");
    }
}

int hash_function(char *word) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash += (int)word[i];
    }
    return hash % TABLE_SIZE;
}

int check_spam(word_t *table, char *buffer) {
    int spam_count = 0;
    char words[MAX_BUFFER_SIZE][WORD_LENGTH];
    char *token;
    int index;

    strcpy(buffer, strtok(buffer, "."));
    token = strtok(NULL, " .,\n");

    while (token != NULL) {
        index = hash_function(token);
        if (strcmp(token, table[index].word) == 0) {
            table[index].count++;
        } else {
            strcpy(table[index].word, token);
            strcpy(words[spam_count], token);
            spam_count++;
        }

        if (spam_count >= THRESHOLD) {
            break;
        }

        token = strtok(NULL, " .,\n");
    }

    for (int i = 0; i < spam_count; i++) {
        index = hash_function(words[i]);
        if (table[index].count > 1) {
            printf("Potential spam: %s\n", words[i]);
            return 1;
        }
    }

    return 0;
}

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_BUFFER_SIZE];
    word_t table[TABLE_SIZE];

    init_table(table);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        bzero(buffer, MAX_BUFFER_SIZE);
        read(newsockfd, buffer, MAX_BUFFER_SIZE);

        if (check_spam(table, buffer) == 1) {
            close(newsockfd);
            continue;
        }

        write(newsockfd, buffer, strlen(buffer) + 1);
        close(newsockfd);
    }

    return 0;
}