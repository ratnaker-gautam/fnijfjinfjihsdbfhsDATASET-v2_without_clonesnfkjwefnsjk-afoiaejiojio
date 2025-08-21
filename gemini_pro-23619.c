//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: Romeo and Juliet
// 'Tis but thy exam, wherefore art thou exam?
// Remove thy date and label, and I'll be none.
// What's in a question? That which we call a quiz,
// By any other name would grade as sweet.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Array of questions and answers
typedef struct {
    char *question;
    char *answer;
} Question;
Question questions[] = {
    {
        "Wherefore art thou Romeo?",
        "Romeo, doff thy name, and for that name, which is no part of thee, take all myself.",
    },
    {
        "But soft! what light through yonder window breaks?",
        "It is the east, and Juliet is the sun.",
    },
    {
        "If I profane with my unworthy hand this holy shrine, the gentle sin is this:",
        "My lips, two blushing pilgrims, ready stand to smooth that rough touch with a tender kiss.",
    },
};

// Get a random question from the array
Question *get_random_question() {
    return &questions[rand() % (sizeof(questions) / sizeof(Question))];
}

// Prompt the user for an answer to the question
void ask_question(Question *question) {
    printf("%s\n", question->question);
    char answer[1024];
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = '\0';
    if (strcmp(answer, question->answer) == 0) {
        printf("Correct!\n");
    } else {
        printf("Incorrect.\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of 10 random questions
    Question *questions[10];
    for (int i = 0; i < 10; i++) {
        questions[i] = get_random_question();
    }

    // Ask the user each question
    for (int i = 0; i < 10; i++) {
        ask_question(questions[i]);
    }

    // Print the score
    int score = 0;
    for (int i = 0; i < 10; i++) {
        if (strcmp(questions[i]->answer, "") == 0) {
            score++;
        }
    }
    printf("Your score is %d/10.\n", score);

    return 0;
}