//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100

typedef struct {
    char *text;
    char *context;
} fortune;

fortune fortunes[MAX_FORTUNES] = {
    {"You will meet a tall, dark stranger. ", "love"},
    {"A financial opportunity is coming your way. ", "money"},
    {"You will take a trip to an exotic location. ", "travel"},
    {"Someone close to you will betray you. ", "betrayal"},
    {"You will experience a sudden change in your life. ", "change"},
    {"Your hard work will pay off soon. ", "reward"},
    {"You will receive unexpected news. ", "news"},
    {"A new friendship will blossom. ", "friendship"},
    {"You will overcome a challenge. ", "challenge"},
    {"You will have a lucky day. ", "luck"}
};

void shuffle_array(int *array, int size) {
    int i, j, temp;
    for (i = 0; i < size; i++) {
        j = rand() % size;
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int choice;
    char input[100];
    char *token;
    srand(time(NULL));
    shuffle_array(fortunes, MAX_FORTUNES);

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("What would you like your fortune to be about? ");
    scanf("%s", input);
    token = strtok(input, " ");
    while (token!= NULL) {
        if (token[0] == '\0') {
            break;
        }
        choice = 0;
        while (choice < MAX_FORTUNES && strcasecmp(token, fortunes[choice].context)!= 0) {
            choice++;
        }
        if (choice < MAX_FORTUNES) {
            printf("%s\n", fortunes[choice].text);
        } else {
            printf("Sorry, I don't have any fortunes related to '%s'.\n", token);
        }
        token = strtok(NULL, " ");
    }

    return 0;
}