//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of questions and choices
#define MAX_QUESTIONS 10
#define MAX_CHOICES 5

// Define the structure of a question
typedef struct {
    char question[100];
    char choices[MAX_CHOICES][50];
    char correct_answer;
} Question;

// Define the array of questions
Question questions[] = {
    {"What is the capital of France?", {"Paris", "London", "Rome", "Madrid", "Berlin"}, 'A'},
    {"What is the largest ocean in the world?", {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean", "Southern Ocean"}, 'A'},
    {"What is the chemical symbol for gold?", {"Au", "Ag", "Cu", "Fe", "Pb"}, 'A'},
    {"Who is the author of the novel 'Pride and Prejudice'?", {"Jane Austen", "Charles Dickens", "William Shakespeare", "Mark Twain", "Emily Bronte"}, 'A'},
    {"What is the name of the largest moon in the solar system?", {"Ganymede", "Titan", "Callisto", "Io", "Europa"}, 'A'},
    {"What is the currency of Japan?", {"Yen", "Dollar", "Euro", "Pound", "Rupee"}, 'A'},
    {"What is the name of the tallest mountain in the world?", {"Mount Everest", "K2", "Kangchenjunga", "Lhotse", "Makalu"}, 'A'},
    {"What is the name of the river that flows through London?", {"Thames", "Seine", "Rhine", "Danube", "Volga"}, 'A'},
    {"What is the name of the largest country in the world by land area?", {"Russia", "Canada", "China", "United States", "Brazil"}, 'A'},
    {"What is the name of the first person to walk on the moon?", {"Neil Armstrong", "Buzz Aldrin", "Michael Collins", "Alan Shepard", "Yuri Gagarin"}, 'A'}
};

// Function to shuffle the order of the questions
void shuffle_questions(Question *questions, int num_questions) {
    for (int i = 0; i < num_questions; i++) {
        int j = rand() % num_questions;
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

// Function to display a question and its choices
void display_question(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < MAX_CHOICES; i++) {
        printf("%d. %s\n", i + 1, question.choices[i]);
    }
}

// Function to get the user's answer
char get_answer() {
    char answer;
    printf("Enter your answer (A, B, C, D, or E): ");
    scanf(" %c", &answer);
    return answer;
}

// Function to check if the user's answer is correct
int check_answer(Question question, char answer) {
    return (answer == question.correct_answer);
}

// Function to calculate the user's score
int calculate_score(int num_questions, int num_correct_answers) {
    return (num_correct_answers * 100) / num_questions;
}

// Function to display the user's score
void display_score(int score) {
    printf("Your score is %d%%\n", score);
}

// Main function
int main() {
    // Shuffle the order of the questions
    shuffle_questions(questions, MAX_QUESTIONS);

    // Display the questions and get the user's answers
    int num_correct_answers = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(questions[i]);
        char answer = get_answer();
        if (check_answer(questions[i], answer)) {
            num_correct_answers++;
        }
    }

    // Calculate and display the user's score
    int score = calculate_score(MAX_QUESTIONS, num_correct_answers);
    display_score(score);

    return 0;
}