//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RESPONSES 100
#define MAX_RESPONSE_LENGTH 80

typedef struct {
    char *response;
    int length;
} Response;

Response responses[MAX_RESPONSES];
int num_responses = 0;

void add_response(char *response) {
    if (num_responses >= MAX_RESPONSES) {
        printf("Error: too many responses!\n");
        return;
    }
    responses[num_responses] = (Response) {
       .response = response,
       .length = strlen(response)
    };
    num_responses++;
}

int main() {
    srand(time(0));
    add_response("It is certain");
    add_response("It is decidedly so");
    add_response("Yes definitely");
    add_response("Without a doubt");
    add_response("You may rely on it");
    add_response("As I see it, yes");
    add_response("Most likely");
    add_response("Outlook good");
    add_response("Yes");
    add_response("Signs point to yes");
    add_response("Reply hazy, try again");
    add_response("Ask again later");
    add_response("Better not tell you now");
    add_response("Cannot predict now");
    add_response("Concentrate and ask again");
    add_response("Don't count on it");
    add_response("Outlook not so good");
    add_response("Very doubtful");

    printf("Welcome to the Automated Fortune Teller!\n");

    while (1) {
        printf("Ask me a question:\n");
        char question[MAX_RESPONSE_LENGTH];
        fgets(question, MAX_RESPONSE_LENGTH, stdin);
        question[strcspn(question, "\n")] = '\0';

        int response_index = rand() % num_responses;
        Response response = responses[response_index];

        printf("The magic 8-ball says: %s\n", response.response);
    }

    return 0;
}