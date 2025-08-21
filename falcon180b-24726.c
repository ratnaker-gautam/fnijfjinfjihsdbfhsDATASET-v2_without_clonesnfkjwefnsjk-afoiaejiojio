//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *question;
    char *answer;
} Fortune;

Fortune fortunes[] = {
    {"What is your name?", "My name is Fortune."},
    {"What is your quest?", "To tell fortunes, of course!"},
    {"What is your favorite color?", "I don't have a favorite color."},
    {"What is the meaning of life?", "42."},
    {"What is the airspeed velocity of an unladen swallow?", "African or European?"},
    {"Why did the chicken cross the road?", "To get to the other side."},
    {"What came first, the chicken or the egg?", "The egg, obviously."},
    {"What is the sound of one hand clapping?", "Silence."},
    {"If a tree falls in the forest and no one is around to hear it, does it make a sound?", "Yes, it does."},
    {"To be or not to be, that is the question.", "The answer lies within you."},
    {"All the world's a stage, and all the men and women merely players.", "Life is but a dream."},
    {"To thine own self be true.", "Honesty is the best policy."},
    {"Ask not what your country can do for you, ask what you can do for your country.", "Be the change you wish to see in the world."},
    {"In the end, we will remember not the words of our enemies, but the silence of our friends.", "Speak up for what you believe in."},
    {"Darkness cannot drive out darkness; only light can do that. Hate cannot drive out hate; only love can do that.", "Love conquers all."},
    {"The only way to do great work is to love what you do.", "Find your passion and pursue it."},
    {"Success is not final, failure is not fatal: it is the courage to continue that counts.", "Never give up."},
    {"The future belongs to those who believe in the beauty of their dreams.", "Believe in yourself and your dreams will come true."},
    {"Life is 10% what happens to us and 90% how we react to it.", "Choose your attitude wisely."},
    {"If you want to live a happy life, tie it to a goal, not to people or things.", "Set goals and strive towards them."},
    {"Don't watch the clock; do what it does. Keep going.", "Perseverance is key to success."},
    {"The best and most beautiful things in the world cannot be seen or even touched - they must be felt with the heart.", "Follow your heart."},
    {"The only true wisdom is in knowing you know nothing.", "Stay humble and keep learning."},
    {"Life is too short to wake up in the morning with regrets. So, love the people who treat you right. Forget about the ones who don't. Believe everything happens for a reason. If you get a chance, take it. If it changes your life, let it. Nobody said life would be easy, they just promised it would most likely be worth it.", "Live life to the fullest."}
};

int main() {
    srand(time(NULL));
    int choice;
    char input[100];
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will answer your questions with the wisdom of the ages.\n");
    printf("Ask me anything, but beware: my answers may be cryptic or profound.\n");
    while (1) {
        printf("Type 'quit' to exit, or ask me a question:\n");
        fgets(input, 100, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        choice = rand() % sizeof(fortunes)/sizeof(Fortune);
        printf("%s\n", fortunes[choice].answer);
    }
    return 0;
}