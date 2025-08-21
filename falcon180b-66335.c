//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char *text;
    int length;
} Fortune;

Fortune fortunes[] = {
    {"In the ruins of the old world, you will find new hope."},
    {"The radiation may linger, but so does the human spirit."},
    {"From the ashes of despair, a new civilization will rise."},
    {"The wasteland is harsh, but it also offers freedom."},
    {"Survival is not just about staying alive, but living with purpose."},
    {"Amidst the ruins of technology, the power of nature endures."},
    {"The scars of the past remind us to build a better future."},
    {"In this desolate world, true strength comes from within."},
    {"The journey may be perilous, but the destination is worth it."},
    {"Even in darkness, there is always a glimmer of light."}
};

void print_fortune(Fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    srand(time(NULL));

    int num_fortunes = sizeof(fortunes) / sizeof(Fortune);
    char response[MAX_FORTUNE_LENGTH];

    while (1) {
        printf("Ask me your question:\n");
        fgets(response, MAX_FORTUNE_LENGTH, stdin);

        response[strcspn(response, "\n")] = '\0';
        for (int i = 0; i < strlen(response); i++) {
            response[i] = toupper(response[i]);
        }

        int fortune_index = rand() % num_fortunes;
        print_fortune(fortunes[fortune_index]);
    }

    return 0;
}