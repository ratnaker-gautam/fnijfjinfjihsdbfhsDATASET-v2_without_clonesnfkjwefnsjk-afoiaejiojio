//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 50
#define MAX_QUESTION_LENGTH 255
#define MAX_NAME_LENGTH 50

// Define a struct for questions
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    int answer_index;  // correct answer index (0 - 3)
} Question;

// Function prototypes
void display_welcome_message();
void print_question(Question q, int question_number);
int get_user_answer();
void calculate_score(int total_questions, int score);
void create_exam(Question *exam);
void surreal_experience();

int main() {
    srand(time(NULL));  // Random seed for question shuffling
    surreality();

    int score = 0;
    char name[MAX_NAME_LENGTH];

    display_welcome_message();
    printf("Enter your name, wanderer of knowledge: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove the newline character

    Question exam[MAX_QUESTIONS];
    create_exam(exam);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        print_question(exam[i], i + 1);
        int user_answer = get_user_answer();
        
        if (user_answer == exam[i].answer_index) {
            printf("The cosmos smiles upon you! Correct!\n");
            score++;
        } else {
            printf("Alas, you have slipped on the banana peel of destiny! Incorrect.\n");
        }
    }

    calculate_score(MAX_QUESTIONS, score);
    return 0;
}

void display_welcome_message() {
    printf("****************************************************\n");
    printf("Welcome to the Surreal Online Examination System!\n");
    printf("****************************************************\n");
}

void print_question(Question q, int question_number) {
    printf("\nQuestion %d: %s\n", question_number, q.question);
    for (int i = 0; i < 4; i++) {
        printf("  %d. %s\n", i + 1, q.options[i]);
    }
}

int get_user_answer() {
    int answer;
    printf("Your answer (1-4): ");
    scanf("%d", &answer);

    while (answer < 1 || answer > 4) {
        printf("An impossible answer! Try again, seeker (1-4): ");
        scanf("%d", &answer);
    }
    return answer - 1;  // convert to 0-index
}

void calculate_score(int total_questions, int score) {
    printf("\nThe final score of your bizarre journey: %d out of %d\n", score, total_questions);
    printf("You have traversed the dimensions of knowledge at a rate of %.2f%%!\n",
           (score / (float)total_questions) * 100);
}

void create_exam(Question *exam) {
    // Sample questions, these could be loaded from a file or created dynamically
    strcpy(exam[0].question, "What flows but is not water?");
    strcpy(exam[0].options[0], "Time");
    strcpy(exam[0].options[1], "Clouds");
    strcpy(exam[0].options[2], "Electricity");
    strcpy(exam[0].options[3], "Dreams");
    exam[0].answer_index = 0; // Time

    strcpy(exam[1].question, "Which creature can fly but belongs to the ground?");
    strcpy(exam[1].options[0], "Penguin");
    strcpy(exam[1].options[1], "Chicken");
    strcpy(exam[1].options[2], "Mushroom");
    strcpy(exam[1].options[3], "Aeroplane");
    exam[1].answer_index = 1; // Chicken

    strcpy(exam[2].question, "What is nothing but can fill a heart?");
    strcpy(exam[2].options[0], "Love");
    strcpy(exam[2].options[1], "Fear");
    strcpy(exam[2].options[2], "Air");
    strcpy(exam[2].options[3], "Happiness");
    exam[2].answer_index = 0; // Love

    // Add more questions to fill the exam
    strcpy(exam[3].question, "What speaks without a mouth?");
    strcpy(exam[3].options[0], "Books");
    strcpy(exam[3].options[1], "Voices in the wind");
    strcpy(exam[3].options[2], "Sound");
    strcpy(exam[3].options[3], "Letters");
    exam[3].answer_index = 2; // Sound

    strcpy(exam[4].question, "What is trapped in a bottle but is not a genie?");
    strcpy(exam[4].options[0], "Light");
    strcpy(exam[4].options[1], "Dreams");
    strcpy(exam[4].options[2], "Air");
    strcpy(exam[4].options[3], "Energy");
    exam[4].answer_index = 2; // Air

    strcpy(exam[5].question, "What can be caught but not thrown?");
    strcpy(exam[5].options[0], "A cold");
    strcpy(exam[5].options[1], "A smile");
    strcpy(exam[5].options[2], "A thought");
    strcpy(exam[5].options[3], "A shadow");
    exam[5].answer_index = 0; // A cold

    strcpy(exam[6].question, "What twinkles but is not a star?");
    strcpy(exam[6].options[0], "Firefly");
    strcpy(exam[6].options[1], "Diamond");
    strcpy(exam[6].options[2], "Daydreams");
    strcpy(exam[6].options[3], "Sunshine");
    exam[6].answer_index = 0; // Firefly

    strcpy(exam[7].question, "What grows without soil?");
    strcpy(exam[7].options[0], "Curiosity");
    strcpy(exam[7].options[1], "Thoughts");
    strcpy(exam[7].options[2], "Love");
    strcpy(exam[7].options[3], "Emotions");
    exam[7].answer_index = 1; // Thoughts

    strcpy(exam[8].question, "What has keys but can't open locks?");
    strcpy(exam[8].options[0], "Map");
    strcpy(exam[8].options[1], "Piano");
    strcpy(exam[8].options[2], "Diary");
    strcpy(exam[8].options[3], "Calculator");
    exam[8].answer_index = 1; // Piano

    strcpy(exam[9].question, "What runs around the forest but never moves?");
    strcpy(exam[9].options[0], "Path");
    strcpy(exam[9].options[1], "River");
    strcpy(exam[9].options[2], "Time");
    strcpy(exam[9].options[3], "Shadow");
    exam[9].answer_index = 0; // Path
}

void surreality() {
    // A function that enhances the surreal experience
    printf("\n*** The realm of surrealism awaits you... ***\n");
    printf("As you prepare to embark on this examination,\n");
    printf("You see a tree sprouting clock faces and melting questions.\n");
    printf("Prepare your mind to dance with answers in a sea of uncertainty!\n");
}