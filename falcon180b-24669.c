//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random sentence
void generate_sentence(char* sentence) {
    const char* words[] = {"The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
    int num_words = sizeof(words) / sizeof(char*);
    int i;

    for (i = 0; i < 10; i++) {
        int rand_index = rand() % num_words;
        strcat(sentence, words[rand_index]);
        strcat(sentence, " ");
    }

    sentence[strlen(sentence) - 1] = '\0';
}

// Function to check if the typed sentence is correct
int check_sentence(char* typed_sentence, char* correct_sentence) {
    int i;

    for (i = 0; i < strlen(correct_sentence); i++) {
        if (typed_sentence[i]!= correct_sentence[i]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int num_sentences = 10;
    int correct_count = 0;
    int total_count = 0;
    int i;
    char typed_sentence[100];
    char correct_sentence[100];
    double wpm = 0.0;
    time_t start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < num_sentences; i++) {
        generate_sentence(correct_sentence);
        printf("Sentence %d: %s\n", i+1, correct_sentence);

        time(&start_time);
        fgets(typed_sentence, sizeof(typed_sentence), stdin);
        time(&end_time);

        if (check_sentence(typed_sentence, correct_sentence)) {
            correct_count++;
        }

        total_count++;

        double elapsed_time = difftime(end_time, start_time);
        wpm += (60.0 / elapsed_time) * strlen(correct_sentence);
    }

    printf("You typed %d out of %d sentences correctly.\n", correct_count, num_sentences);
    printf("Your typing speed is %.2f WPM.\n", wpm / num_sentences);

    return 0;
}