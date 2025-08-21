//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store the question and answer options
typedef struct {
    char question[256];
    char options[4][64];
    int correct_answer;
} question;

// Function to generate a random number between 0 and n-1
int random_number(int n) {
    return rand() % n;
}

// Function to swap two elements in an array
void swap(void *a, void *b, size_t size) {
    char tmp[size];
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

// Function to shuffle the order of the answer options
void shuffle_options(question *q) {
    for (int i = 0; i < 3; i++) {
        int j = random_number(4);
        swap(&q->options[i], &q->options[j], sizeof(char[64]));
    }
}

// Function to print the question and answer options
void print_question(question *q) {
    printf("%s\n", q->question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q->options[i]);
    }
}

// Function to get the user's answer
int get_answer() {
    int answer;
    printf("Enter your answer (1-4): ");
    scanf("%d", &answer);
    return answer;
}

// Function to check if the user's answer is correct
int check_answer(question *q, int answer) {
    return answer == q->correct_answer;
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Create an array of questions
    question questions[] = {
        {"What is the capital of France?", {"Paris", "London", "Rome", "Madrid"}, 0},
        {"What is the largest ocean in the world?", {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"}, 0},
        {"What is the highest mountain in the world?", {"Mount Everest", "K2", "Kangchenjunga", "Lhotse"}, 0},
        {"Who is the author of the novel 'To Kill a Mockingbird'?", {"Harper Lee", "Mark Twain", "Ernest Hemingway", "F. Scott Fitzgerald"}, 0},
        {"What is the chemical symbol for gold?", {"Au", "Ag", "Cu", "Fe"}, 0}
    };

    // Shuffle the order of the questions
    for (int i = 0; i < 5; i++) {
        int j = random_number(5);
        swap(&questions[i], &questions[j], sizeof(question));
    }

    // Shuffle the order of the answer options for each question
    for (int i = 0; i < 5; i++) {
        shuffle_options(&questions[i]);
    }

    // Print the questions and get the user's answers
    int score = 0;
    for (int i = 0; i < 5; i++) {
        print_question(&questions[i]);
        int answer = get_answer();
        if (check_answer(&questions[i], answer)) {
            score++;
        }
    }

    // Print the score
    printf("Your score is %d/5\n", score);

    return 0;
}