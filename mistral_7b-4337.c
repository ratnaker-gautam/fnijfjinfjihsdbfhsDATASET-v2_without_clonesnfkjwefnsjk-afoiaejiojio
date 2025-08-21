//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define NUM_ANSWERS 4

struct answer {
    char* text;
    int probability;
};

struct question {
    char* text;
    struct answer answers[NUM_ANSWERS];
};

struct question queries[MAX_QUESTIONS] = {
    {
        "What color is the future?",
        {
            {"Red as a setting sun.", 30},
            {"Green like the first leaves in Spring.", 40},
            {"Black as the night sky.", 35},
            {"Blue like the endless ocean.", 55}
        }
    },
    {
        "What shape is your destiny?",
        {
            {"Square, solid and unyielding.", 25},
            {"Triangle, balanced and harmonious.", 45},
            {"Circle, infinite and endless.", 50},
            {"Star, bright and full of hope.", 40}
        }
    },
    {
        "What is the sound of tomorrow?",
        {
            {"The gentle lapping of waves.", 20},
            {"The roaring of a lion.", 10},
            {"The whispering of leaves.", 35},
            {"The melody of a violin.", 45}
        }
    },
    // Add more questions here
};

int roll_dice() {
    return rand() % 100 + 1;
}

int find_matching_answer(struct question* q, int roll) {
    int i;
    int min_diff = 100;
    int answer_index = 0;

    for (i = 0; i < NUM_ANSWERS; i++) {
        int diff = abs(roll - q->answers[i].probability);
        if (diff < min_diff) {
            min_diff = diff;
            answer_index = i;
        }
    }

    return answer_index;
}

void print_question_and_answer(struct question* q) {
    printf("\n%s\n", q->text);
    int i;
    for (i = 0; i < NUM_ANSWERS; i++) {
        printf("%d. %s\n", i + 1, q->answers[i].text);
    }
    printf("\nYour roll: %d\n", roll_dice());

    int answer_index = find_matching_answer(q, roll_dice());
    printf("Answer: %d. %s\n", answer_index + 1, q->answers[answer_index].text);
}

int main() {
    srand(time(NULL));

    int q_index;
    for (q_index = 0; q_index < MAX_QUESTIONS; q_index++) {
        print_question_and_answer(&queries[q_index]);
        printf("\nPress enter to ask another question...\n");
        getchar();
    }

    return 0;
}