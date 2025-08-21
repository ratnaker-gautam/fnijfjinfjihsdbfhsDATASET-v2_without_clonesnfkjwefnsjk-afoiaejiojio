//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_FORTUNES 100

typedef struct {
    char text[100];
    bool is_question;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void generate_fortunes() {
    FILE* file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    char line[100];
    int count = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (count >= MAX_FORTUNES) {
            printf("Warning: truncating fortunes file.\n");
            break;
        }
        fortunes[count].text[0] = '\0';
        strncat(fortunes[count].text, line, sizeof(fortunes[count].text) - 1);
        fortunes[count].is_question = false;
        count++;
    }

    fclose(file);
    num_fortunes = count;
}

void ask_question() {
    printf("Ask me anything...\n");
    char input[100];
    fgets(input, sizeof(input), stdin);

    char* question = strtok(input, ",.?!");
    if (question == NULL || strlen(question) == 0) {
        printf("Invalid question.\n");
        return;
    }

    bool found_match = false;
    for (int i = 0; i < num_fortunes; i++) {
        if (strstr(fortunes[i].text, question)!= NULL) {
            printf("%s\n", fortunes[i].text);
            found_match = true;
        }
    }

    if (!found_match) {
        printf("I'm sorry, I don't know the answer to that question.\n");
    }
}

int main() {
    srand(time(NULL));

    generate_fortunes();

    while (true) {
        ask_question();
    }

    return 0;
}