//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>
#include <ctype.h>

#define PORT 8080
#define MAXLINE 1024
#define MIN_WORD_LENGTH 4
#define MAX_WORDS 100
#define THRESHOLD 5

char words[MAX_WORDS][MIN_WORD_LENGTH];
int word_count = 0;

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWord(char *str) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(words[i], str) == 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    int sockfd, new_sockfd, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAXLINE], word[MIN_WORD_LENGTH];
    int num_words = 0;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Spam Detection System listening on port %d...\n", PORT);

    while (1) {
        client_len = sizeof(client_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

        if (new_sockfd < 0) {
            perror("accept");
            continue;
        }

        read(new_sockfd, buffer, MAXLINE);
        close(new_sockfd);

        toLower(buffer);
        char *token = strtok(buffer, " ");

        while (token != NULL) {
            strcpy(word, token);

            if (strlen(word) >= MIN_WORD_LENGTH) {
                if (!isWord(word)) {
                    if (++num_words > THRESHOLD) {
                        printf("SPAM DETECTED: %s\n", buffer);
                        break;
                    }

                    strcpy(words[word_count++], word);
                }
            }

            token = strtok(NULL, " ");
        }

        memset(buffer, 0, MAXLINE);
        memset(words, 0, sizeof(words));
        word_count = 0;
    }

    close(sockfd);
    return 0;
}