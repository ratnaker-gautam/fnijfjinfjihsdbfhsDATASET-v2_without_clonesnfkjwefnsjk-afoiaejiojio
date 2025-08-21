//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_LINE_LENGTH 1024
#define PORT 8080

typedef struct {
    char name[50];
    float age;
    char gender;
    char occupation[50];
} Person;

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE_LENGTH];
    char *data = NULL;
    Person person;
    FILE *fp = NULL;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &clilen);

    bzero(buffer, MAX_LINE_LENGTH);
    read(newsockfd, buffer, MAX_LINE_LENGTH);

    data = strtok(buffer, ",");
    strcpy(person.name, data);
    data = strtok(NULL, ",");
    person.age = atof(data);
    data = strtok(NULL, ",");
    person.gender = data[0];
    data = strtok(NULL, ",");
    strcpy(person.occupation, data);

    fp = fopen("data.csv", "a");
    fprintf(fp, "%s,%f,%c,%s\n", person.name, person.age, person.gender, person.occupation);
    fclose(fp);

    bzero(buffer, MAX_LINE_LENGTH);
    send(newsockfd, "Data received and saved!\n", strlen("Data received and saved!\n"), 0);

    close(newsockfd);
    close(sockfd);

    return 0;
}