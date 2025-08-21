//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store question and answer
typedef struct Question {
    char question[100];
    char answers[4][100];
    int correct_answer;
} Question;

// Structure to store student's response
typedef struct Response {
    int question_number;
    int answer_given;
} Response;

// Function to print the question and answer choices
void print_question(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, question.answers[i]);
    }
}

// Function to get the user's response
Response get_response() {
    Response response;
    printf("Enter question number (1-%d): ", 10);
    scanf("%d", &response.question_number);
    printf("Enter answer (1-4): ");
    scanf("%d", &response.answer_given);
    return response;
}

// Function to recursively take the exam
Response take_exam(Question questions[], int num_questions, int current_question) {
    if (current_question == num_questions) {
        return get_response();
    } else {
        print_question(questions[current_question]);
        Response response = get_response();
        return take_exam(questions, num_questions, current_question + 1);
    }
}

// Function to grade the exam
int grade_exam(Question questions[], Response responses[], int num_questions) {
    int score = 0;
    for (int i = 0; i < num_questions; i++) {
        if (responses[i].answer_given == questions[i].correct_answer) {
            score++;
        }
    }
    return score;
}

// Main function
int main() {
    // Create a set of questions
    Question questions[] = {
        {"What is the capital of France?", {"Paris", "London", "Rome", "Madrid"}, 1},
        {"What is the largest ocean in the world?", {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"}, 1},
        {"What is the highest mountain in the world?", {"Mount Everest", "K2", "Kangchenjunga", "Lhotse"}, 1},
        {"What is the chemical symbol for gold?", {"Au", "Ag", "Cu", "Fe"}, 1},
        {"What is the name of the largest planet in our solar system?", {"Jupiter", "Saturn", "Uranus", "Neptune"}, 1},
        {"What is the name of the smallest planet in our solar system?", {"Mercury", "Venus", "Mars", "Pluto"}, 1},
        {"What is the name of the first person to walk on the moon?", {"Neil Armstrong", "Buzz Aldrin", "Alan Shepard", "Yuri Gagarin"}, 1},
        {"What is the name of the inventor of the telephone?", {"Alexander Graham Bell", "Thomas Edison", "Nikola Tesla", "Guglielmo Marconi"}, 1},
        {"What is the name of the first computer virus?", {"Creeper", "Elk Cloner", "Jerusalem", "Brain"}, 1},
        {"What is the name of the most popular programming language in the world?", {"Python", "Java", "C", "JavaScript"}, 1}
    };

    // Get the number of questions
    int num_questions = sizeof(questions) / sizeof(questions[0]);

    // Take the exam
    Response responses[num_questions];
    for (int i = 0; i < num_questions; i++) {
        responses[i] = take_exam(questions, num_questions, i);
    }

    // Grade the exam
    int score = grade_exam(questions, responses, num_questions);

    // Print the score
    printf("Your score is %d/%d\n", score, num_questions);

    return 0;
}