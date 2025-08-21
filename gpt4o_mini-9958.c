//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_KNIGHTS 10

typedef struct {
    char name[50];
    int score;
} Knight;

typedef struct {
    char question[256];
    char options[4][100];
    int correct_option;
} Question;

void initialize_questions(Question questions[]);
void display_question(Question question);
int get_knight_index(Knight knights[], char* name, int count);
void record_score(Knight knights[], int index, int score, int count);
void display_results(Knight knights[], int count);

int main() {
    Knight knights[MAX_KNIGHTS] = {{"Sir Lancelot", 0}, {"Lady Guinevere", 0}, {"Sir Gawain", 0}, {"Sir Bedivere", 0}, {"Lady Morgana", 0}};
    int knight_count = 5; // Predefined number of knights for the example
    char knight_name[50];
    int knight_index;

    printf("Welcome to the Medieval Examination of Chivalry!\n");
    printf("Enter the name of the noble knight to embark on this quest: ");
    fgets(knight_name, sizeof(knight_name), stdin);
    strtok(knight_name, "\n"); // Remove trailing newline

    knight_index = get_knight_index(knights, knight_name, knight_count);
    if (knight_index == -1) {
        printf("Thou art not known in these lands! Please try again, noble knight.\n");
        return 1;
    }

    Question questions[MAX_QUESTIONS];
    initialize_questions(questions);
    
    int score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(questions[i]);
        printf("Thy answer (1-4): ");
        int answer;
        scanf("%d", &answer);
        if (answer - 1 == questions[i].correct_option) {
            printf("Aye! Thou art correct!\n");
            score++;
        } else {
            printf("Alas! That answer be wrong.\n");
        }
    }

    record_score(knights, knight_index, score, knight_count);
    display_results(knights, knight_count);

    printf("Thank thee for participating in the examination. Fare thee well!\n");
    return 0;
}

void initialize_questions(Question questions[]) {
    strcpy(questions[0].question, "What is the code of conduct followed by knights?");
    strcpy(questions[0].options[0], "A. Code of Honor");
    strcpy(questions[0].options[1], "B. Code of Chivalry");
    strcpy(questions[0].options[2], "C. Code of Oath");
    strcpy(questions[0].options[3], "D. Code of Fealty");
    questions[0].correct_option = 1;

    strcpy(questions[1].question, "Who was the legendary king of Britain?");
    strcpy(questions[1].options[0], "A. King Arthur");
    strcpy(questions[1].options[1], "B. King Richard");
    strcpy(questions[1].options[2], "C. King Henry");
    strcpy(questions[1].options[3], "D. King John");
    questions[1].correct_option = 0;

    strcpy(questions[2].question, "What sword did King Arthur wield?");
    strcpy(questions[2].options[0], "A. Excalibur");
    strcpy(questions[2].options[1], "B. Durendal");
    strcpy(questions[2].options[2], "C. Caliburn");
    strcpy(questions[2].options[3], "D. Joyeuse");
    questions[2].correct_option = 0;

    strcpy(questions[3].question, "What was the primary duty of a knight?");
    strcpy(questions[3].options[0], "A. To Protect the Realm");
    strcpy(questions[3].options[1], "B. To Hunt Dragons");
    strcpy(questions[3].options[2], "C. To Sing Ballads");
    strcpy(questions[3].options[3], "D. To Attend Feasts");
    questions[3].correct_option = 0;

    strcpy(questions[4].question, "Who was the lady of the lake who gave Arthur his sword?");
    strcpy(questions[4].options[0], "A. Morgan le Fay");
    strcpy(questions[4].options[1], "B. Elaine");
    strcpy(questions[4].options[2], "C. Viviane");
    strcpy(questions[4].options[3], "D. Guinevere");
    questions[4].correct_option = 2;
}

void display_question(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", question.options[i]);
    }
}

int get_knight_index(Knight knights[], char* name, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(knights[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void record_score(Knight knights[], int index, int score, int count) {
    knights[index].score = score;
}

void display_results(Knight knights[], int count) {
    printf("\nFinal scores of the noble knights:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d points\n", knights[i].name, knights[i].score);
    }
}