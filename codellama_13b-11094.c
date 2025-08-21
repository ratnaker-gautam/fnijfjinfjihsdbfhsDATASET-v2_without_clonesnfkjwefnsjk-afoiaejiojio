//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: surprised
/*
 * Unique C Online Examination System
 * Programmer: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_ANSWERS 10

// Structure to store question information
struct Question {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correct_answer;
};

// Structure to store user information
struct User {
    char name[256];
    int score;
    int time_taken;
};

// Function to generate a random number
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to shuffle the options
void shuffle_options(char options[MAX_OPTIONS][256]) {
    for (int i = 0; i < MAX_OPTIONS; i++) {
        int random_index = generate_random_number(0, MAX_OPTIONS - 1);
        char temp[256];
        strcpy(temp, options[i]);
        strcpy(options[i], options[random_index]);
        strcpy(options[random_index], temp);
    }
}

// Function to display the questions
void display_questions(struct Question questions[MAX_QUESTIONS]) {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%d. %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("\n");
    }
}

// Function to display the result
void display_result(struct User user) {
    printf("Your name: %s\n", user.name);
    printf("Your score: %d\n", user.score);
    printf("Time taken: %d\n", user.time_taken);
}

int main() {
    // Initialize the questions
    struct Question questions[MAX_QUESTIONS] = {
        {"What is the capital of India?", {"Mumbai", "Delhi", "Bangalore", "Chennai"}, 1},
        {"What is the capital of USA?", {"Washington DC", "Los Angeles", "New York", "Chicago"}, 0},
        {"What is the capital of China?", {"Beijing", "Shanghai", "Guangzhou", "Shenzhen"}, 0},
        {"What is the capital of Japan?", {"Tokyo", "Osaka", "Kyoto", "Sapporo"}, 0},
        {"What is the capital of Russia?", {"Moscow", "Saint Petersburg", "Novosibirsk", "Krasnoyarsk"}, 0},
        {"What is the capital of Brazil?", {"Sao Paulo", "Rio de Janeiro", "Brasilia", "Salvador"}, 2},
        {"What is the capital of Canada?", {"Ottawa", "Toronto", "Vancouver", "Montreal"}, 0},
        {"What is the capital of Australia?", {"Sydney", "Melbourne", "Perth", "Brisbane"}, 0},
        {"What is the capital of India?", {"Mumbai", "Delhi", "Bangalore", "Chennai"}, 1},
        {"What is the capital of USA?", {"Washington DC", "Los Angeles", "New York", "Chicago"}, 0}
    };

    // Initialize the user
    struct User user;
    strcpy(user.name, "John Doe");
    user.score = 0;
    user.time_taken = 0;

    // Display the questions
    display_questions(questions);

    // Ask the questions
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        char option[256];
        printf("%d. Enter your answer: ", i + 1);
        scanf("%s", option);
        if (strcmp(option, questions[i].options[questions[i].correct_answer]) == 0) {
            user.score++;
        }
    }

    // Display the result
    display_result(user);

    return 0;
}