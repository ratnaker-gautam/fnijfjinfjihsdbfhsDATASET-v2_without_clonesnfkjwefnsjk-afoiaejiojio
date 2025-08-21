//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ELEMENT_COUNT 10

const char *elements[ELEMENT_COUNT] = {
    "Hydrogen (H)",
    "Helium (He)",
    "Lithium (Li)",
    "Beryllium (Be)",
    "Boron (B)",
    "Carbon (C)",
    "Nitrogen (N)",
    "Oxygen (O)",
    "Fluorine (F)",
    "Neon (Ne)"
};

const char *funny_facts[ELEMENT_COUNT] = {
    "Hydrogen: It's the lightest, but don't let it float away!",
    "Helium: Talk funny? Nope, just a gas!",
    "Lithium: For when life gets rocky, just recharge with a battery!",
    "Beryllium: The only thing harder than my workout routine!",
    "Boron: It's a real 'B'-lieve it or not element!",
    "Carbon: The backbone of life, now just keep your backbone straight!",
    "Nitrogen: Makes up 78% of the air, but don’t go holding your breath!",
    "Oxygen: Essential for life, but too much and you'll hyperventilate!",
    "Fluorine: It's just a bit too reactive for casual tea!",
    "Neon: A light in the darkness, literally!"
};

void shuffle_array(int *array, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void ask_question(int index) {
    printf("What element is this? (Hint: %s)\n", funny_facts[index]);
}

int get_user_answer() {
    char buffer[50];
    fgets(buffer, sizeof(buffer), stdin);
    return atoi(buffer);
}

int main() {
    srand(time(0));
    int indexes[ELEMENT_COUNT];
    for (int i = 0; i < ELEMENT_COUNT; i++) {
        indexes[i] = i;
    }
    
    shuffle_array(indexes, ELEMENT_COUNT);
    
    int score = 0;
    
    printf("Welcome to the Laugh-Out-Loud Periodic Table Quiz!\n");
    printf("You'll be laughing all the way to the science fair!\n");
    
    for (int i = 0; i < ELEMENT_COUNT; i++) {
        ask_question(indexes[i]);
        printf("Enter the number of the element (0 - %d): ", ELEMENT_COUNT - 1);
        
        int answer = get_user_answer();
        if (answer == indexes[i]) {
            printf("Correct! 🎉 You must be a chemistry genius!\n");
            score++;
        } else {
            printf("Oops! That's not right! The correct answer is %s.\n", elements[indexes[i]]);
        }
    }
    
    printf("Your final score is: %d out of %d!\n", score, ELEMENT_COUNT);
    printf("Thanks for playing! Remember, chemistry is all about reactions... especially the ones when you got answers wrong!\n");

    return 0;
}