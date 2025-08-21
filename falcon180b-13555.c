//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>

#define MAX_CHARS 100

void clear_screen() {
    system("clear");
}

void print_instructions() {
    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be given a sentence to type as quickly and accurately as possible.\n");
    printf("Press ENTER to continue...\n");
}

void print_sentence(char *sentence) {
    printf("\n");
    printf("Type the following sentence:\n");
    printf("%s\n", sentence);
}

int main() {
    clear_screen();
    print_instructions();

    char sentence[MAX_CHARS];
    strcpy(sentence, "The quick brown fox jumps over the lazy dog.");
    print_sentence(sentence);

    int ch;
    int start_time = clock();

    printf("Press ENTER to start typing...\n");
    scanf("%d", &ch);

    while (1) {
        char c = getchar();
        if (c == '\n') {
            int end_time = clock();
            int elapsed_time = end_time - start_time;
            int words_per_minute = (MAX_CHARS / elapsed_time) * 60;

            printf("\n");
            printf("You typed: %s\n", sentence);
            printf("Elapsed time: %d seconds\n", elapsed_time);
            printf("Words per minute: %d\n", words_per_minute);

            if (strcmp(sentence, "") == 0) {
                printf("Error: You did not type anything.\n");
            } else if (strcmp(sentence, "The quick brown fox jumps over the lazy dog.") == 0) {
                printf("Congratulations! You typed the sentence correctly.\n");
            } else {
                printf("Incorrect. The correct sentence is: The quick brown fox jumps over the lazy dog.\n");
            }

            break;
        }
    }

    return 0;
}