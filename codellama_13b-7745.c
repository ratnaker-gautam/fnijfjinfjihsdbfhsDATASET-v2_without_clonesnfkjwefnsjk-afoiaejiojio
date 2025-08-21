//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5

// Structure to store information about a question
typedef struct {
    char question[100];
    char options[MAX_OPTIONS][100];
    char correct_answer[100];
} Question;

// Function to generate a random number between min and max
int random_number(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to shuffle the array of questions
void shuffle(Question* questions, int num_questions) {
    for (int i = 0; i < num_questions; i++) {
        int j = random_number(0, num_questions - 1);
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

// Function to generate a new exam
void generate_exam(Question* questions, int num_questions) {
    // Shuffle the array of questions
    shuffle(questions, num_questions);

    // Generate a random number of questions to include in the exam
    int num_exam_questions = random_number(5, 10);

    // Print the exam questions and options
    for (int i = 0; i < num_exam_questions; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the array of questions
    Question questions[MAX_QUESTIONS] = {
        {"What is the capital of France?", {"Paris", "London", "Berlin", "Rome", "Madrid"}, "Paris"},
        {"What is the largest planet in our solar system?", {"Earth", "Saturn", "Jupiter", "Uranus", "Neptune"}, "Jupiter"},
        {"What is the smallest country in the world?", {"Vatican City", "Monaco", "Liechtenstein", "San Marino", "Nauru"}, "Nauru"},
        {"What is the largest living thing on Earth?", {"Blue whale", "Great Barrier Reef", "Amazon rainforest", "Mount Everest", "Redwood tree"}, "Great Barrier Reef"},
        {"What is the hottest planet in our solar system?", {"Venus", "Mars", "Saturn", "Jupiter", "Mercury"}, "Mercury"},
        {"What is the largest state in the United States?", {"Alaska", "Texas", "California", "New York", "Florida"}, "Alaska"}
    };

    // Generate a new exam
    generate_exam(questions, MAX_QUESTIONS);

    return 0;
}