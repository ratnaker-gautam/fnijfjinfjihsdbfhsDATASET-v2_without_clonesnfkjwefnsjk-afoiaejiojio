//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 100
#define MAX_QUESTIONS 50
#define MAX_OPTION 4

typedef struct {
    char question[256];
    char options[MAX_OPTION][256];
    int answer;
} Question;

typedef struct {
    char name[256];
    int score;
} Candidate;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Exam;

Exam exam;
Candidate candidates[MAX_CANDIDATES];
int total_candidates = 0;

void initialize_exam();
void add_question();
void display_questions();
void take_exam(int candidate_index);
void display_results(int candidate_index);
void swap_shape(int *a, int *b);
void shape_shift(Question *q);
int calculate_score(int candidate_index);

int main() {
    int choice;

    initialize_exam();

    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Add Question\n");
        printf("2. Display Questions\n");
        printf("3. Register Candidate\n");
        printf("4. Take Exam\n");
        printf("5. Display Results\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_question();
                break;
            case 2:
                display_questions();
                break;
            case 3:
                printf("Enter Candidate Name: ");
                scanf("%s", candidates[total_candidates].name);
                candidates[total_candidates].score = 0;
                total_candidates++;
                printf("Candidate Registered Successfully!\n");
                break;
            case 4:
                for (int i = 0; i < total_candidates; i++) {
                    printf("%d. %s\n", i + 1, candidates[i].name);
                }
                printf("Select Candidate to take the exam: ");
                int candidate_index;
                scanf("%d", &candidate_index);
                take_exam(--candidate_index);
                break;
            case 5:
                for (int i = 0; i < total_candidates; i++) {
                    display_results(i);
                }
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid Option!\n");
        }
    }
    return 0;
}

void initialize_exam() {
    exam.total_questions = 0;
}

void add_question() {
    if (exam.total_questions >= MAX_QUESTIONS) {
        printf("Maximum question limit reached!\n");
        return;
    }
    Question *q = &exam.questions[exam.total_questions++];
    printf("Enter Question: ");
    getchar(); // Clear newline
    fgets(q->question, sizeof(q->question), stdin);
    q->question[strcspn(q->question, "\n")] = 0; // Remove newline

    printf("Enter Options (4 options):\n");
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("Option %d: ", i + 1);
        fgets(q->options[i], sizeof(q->options[i]), stdin);
        q->options[i][strcspn(q->options[i], "\n")] = 0; // Remove newline
    }

    printf("Enter Correct Answer (1-4): ");
    scanf("%d", &q->answer);
    shape_shift(q); // Shape-shift the question structure if necessary
}

void shape_shift(Question *q) {
    // Randomly swap the options to change their order
    for (int i = 0; i < MAX_OPTION; i++) {
        int j = rand() % MAX_OPTION;
        swap_shape((int *)&q->options[i], (int *)&q->options[j]);
    }
}

void swap_shape(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void display_questions() {
    printf("\nQuestions in the Exam:\n");
    for (int i = 0; i < exam.total_questions; i++) {
        Question *q = &exam.questions[i];
        printf("%d. %s\n", i + 1, q->question);
        for (int j = 0; j < MAX_OPTION; j++) {
            printf("   Option %d: %s\n", j + 1, q->options[j]);
        }
    }
}

void take_exam(int candidate_index) {
    Candidate *c = &candidates[candidate_index];
    c->score = 0;

    for (int i = 0; i < exam.total_questions; i++) {
        Question *q = &exam.questions[i];
        printf("\nQuestion %d: %s\n", i + 1, q->question);
        for (int j = 0; j < MAX_OPTION; j++) {
            printf("   Option %d: %s\n", j + 1, q->options[j]);
        }
        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer == q->answer) {
            c->score++;
        }
    }
    printf("Exam completed for %s. Your score: %d/%d\n", c->name, c->score, exam.total_questions);
}

void display_results(int candidate_index) {
    Candidate *c = &candidates[candidate_index];
    printf("\nCandidate: %s, Score: %d/%d\n", c->name, c->score, exam.total_questions);
}

int calculate_score(int candidate_index) {
    return candidates[candidate_index].score;
}