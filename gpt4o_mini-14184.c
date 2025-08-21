//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 5
#define MAX_EXAMS 10

struct Question {
    char questionText[256];
    char options[MAX_ANSWERS][256];
    int correctAnswer; // Index of the correct answer (0 to MAX_ANSWERS-1)
};

struct Exam {
    char examTitle[100];
    struct Question questions[MAX_QUESTIONS];
    int totalQuestions;
};

struct User {
    char username[50];
    struct Exam exams[MAX_EXAMS];
    int totalExams;
};

void createExam(struct User *user) {
    if (user->totalExams >= MAX_EXAMS) {
        printf("Maximum exams reached!\n");
        return;
    }
    
    struct Exam newExam;
    printf("Enter exam title: ");
    getchar(); // flush newline
    fgets(newExam.examTitle, sizeof(newExam.examTitle), stdin);
    strtok(newExam.examTitle, "\n"); // Remove newline character
    newExam.totalQuestions = 0;
    
    int numQuestions;
    printf("How many questions do you want to add? ");
    scanf("%d", &numQuestions);
    
    for (int i = 0; i < numQuestions; i++) {
        printf("Enter question %d: ", i + 1);
        getchar(); // flush newline
        fgets(newExam.questions[newExam.totalQuestions].questionText, sizeof(newExam.questions[newExam.totalQuestions].questionText), stdin);
        strtok(newExam.questions[newExam.totalQuestions].questionText, "\n");

        printf("Enter the number of options for this question: ");
        int numOptions;
        scanf("%d", &numOptions);

        for (int j = 0; j < numOptions; j++) {
            printf("Enter option %d: ", j + 1);
            getchar(); 
            fgets(newExam.questions[newExam.totalQuestions].options[j], sizeof(newExam.questions[newExam.totalQuestions].options[j]), stdin);
            strtok(newExam.questions[newExam.totalQuestions].options[j], "\n");
        }

        printf("Enter the correct answer (1 to %d): ", numOptions);
        scanf("%d", &newExam.questions[newExam.totalQuestions].correctAnswer);
        newExam.questions[newExam.totalQuestions].correctAnswer -= 1; // Adjust for zero-indexing

        newExam.totalQuestions++;
        printf("Question %d added successfully!\n", i + 1);
    }
    
    user->exams[user->totalExams] = newExam;
    user->totalExams++;
    printf("Exam \"%s\" created successfully!\n", newExam.examTitle);
}

void takeExam(struct User *user) {
    if (user->totalExams == 0) {
        printf("No exams available to take!\n");
        return;
    }

    printf("Available exams:\n");
    for (int i = 0; i < user->totalExams; i++) {
        printf("%d. %s\n", i + 1, user->exams[i].examTitle);
    }

    int examChoice;
    printf("Select an exam to take (1 to %d): ", user->totalExams);
    scanf("%d", &examChoice);
    examChoice -= 1; // Adjust for zero-indexing

    if (examChoice < 0 || examChoice >= user->totalExams) {
        printf("Invalid choice!\n");
        return;
    }

    int score = 0;
    int totalQuestions = user->exams[examChoice].totalQuestions;

    for (int i = 0; i < totalQuestions; i++) {
        struct Question q = user->exams[examChoice].questions[i];
        printf("\n%s\n", q.questionText);
        for (int j = 0; j < MAX_ANSWERS && strlen(q.options[j]) > 0; j++) {
            printf("%d. %s\n", j + 1, q.options[j]);
        }

        int answer;
        printf("Your answer (1 to %d): ", MAX_ANSWERS);
        scanf("%d", &answer);
        answer -= 1; // Adjust for zero-indexing

        if (answer == q.correctAnswer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %d.\n", q.correctAnswer + 1);
        }
    }

    printf("\nYou scored %d out of %d.\n", score, totalQuestions);
}

void displayResults(struct User *user) {
    printf("User: %s has created %d exams.\n", user->username, user->totalExams);
}

int main() {
    struct User user;
    user.totalExams = 0;
    
    printf("Welcome to the Online Examination System!\n");
    printf("Enter your username: ");
    fgets(user.username, sizeof(user.username), stdin);
    strtok(user.username, "\n"); // Remove newline character
    
    int choice;
    do {
        printf("\n1. Create Exam\n2. Take Exam\n3. View Results\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createExam(&user);
                break;
            case 2:
                takeExam(&user);
                break;
            case 3:
                displayResults(&user);
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}