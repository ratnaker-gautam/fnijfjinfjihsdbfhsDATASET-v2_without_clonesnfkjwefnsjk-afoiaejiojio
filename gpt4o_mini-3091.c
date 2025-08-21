//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int correct_option; // index of the correct option (0-indexed)
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Exam;

void add_question(Exam *exam);
void take_exam(const Exam *exam);
void display_results(int score, int total_questions);
void initialize_exam(Exam *exam);

int main() {
    Exam exam;
    initialize_exam(&exam);
    
    int choice;
    do {
        printf("\n--- Online Examination System ---\n");
        printf("1. Add a Question\n");
        printf("2. Take Exam\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline after scanf
        
        switch (choice) {
            case 1:
                add_question(&exam);
                break;
            case 2:
                take_exam(&exam);
                break;
            case 3:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 3);
    
    return 0;
}

void initialize_exam(Exam *exam) {
    exam->total_questions = 0;
}

void add_question(Exam *exam) {
    if (exam->total_questions >= MAX_QUESTIONS) {
        printf("Maximum question limit reached.\n");
        return;
    }

    Question *new_q = &exam->questions[exam->total_questions];

    printf("Enter the question: ");
    fgets(new_q->question, sizeof(new_q->question), stdin);
    new_q->question[strcspn(new_q->question, "\n")] = 0; // remove newline

    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("Enter option %d: ", i + 1);
        fgets(new_q->options[i], sizeof(new_q->options[i]), stdin);
        new_q->options[i][strcspn(new_q->options[i], "\n")] = 0; // remove newline
    }

    printf("Enter the correct option number (1-%d): ", MAX_OPTIONS);
    scanf("%d", &new_q->correct_option);
    getchar(); // clear newline

    if (new_q->correct_option < 1 || new_q->correct_option > MAX_OPTIONS) {
        printf("Invalid option. Question not added.\n");
        return;
    }

    new_q->correct_option--; // convert to 0-indexed
    exam->total_questions++;
    printf("Question added successfully.\n");
}

void take_exam(const Exam *exam) {
    if (exam->total_questions == 0) {
        printf("No questions available. Please add questions first.\n");
        return;
    }

    int score = 0;
    
    printf("\n--- Taking Exam ---\n");
    for (int i = 0; i < exam->total_questions; i++) {
        Question q = exam->questions[i];
        
        printf("\nQuestion %d: %s\n", i + 1, q.question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, q.options[j]);
        }
        
        int answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);
        getchar(); // clear newline
        
        if (answer - 1 == q.correct_option) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was: %s\n", q.options[q.correct_option]);
        }
    }

    display_results(score, exam->total_questions);
}

void display_results(int score, int total_questions) {
    printf("\n--- Exam Results ---\n");
    printf("You scored %d out of %d.\n", score, total_questions);
    printf("Percentage: %.2f%%\n", (score / (float)total_questions) * 100);
}