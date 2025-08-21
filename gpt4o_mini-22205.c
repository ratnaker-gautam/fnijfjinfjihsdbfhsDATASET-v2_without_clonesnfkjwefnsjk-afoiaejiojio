//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void display_welcome_message() {
    printf("Welcome to the Mystical Fortune Teller!\n");
    printf("Let the stars guide your fortune...\n\n");
}

void ask_question() {
    printf("To unveil your fortune, please answer the following question:\n");
    printf("What is your favorite color? (e.g., Red, Blue, Green, Yellow)\n");
}

char* get_favorite_color() {
    static char color[20];
    fgets(color, sizeof(color), stdin);
    color[strcspn(color, "\n")] = 0;  // Remove newline character
    return color;
}

void choose_fortune(char* color) {
    srand(time(0));
    int index = rand() % 5; // Random index for the fortune
    char* fortunes[5];

    if (strcmp(color, "Red") == 0) {
        fortunes[0] = "Your passion will light the way.";
        fortunes[1] = "Love is in the air; seize the moment.";
        fortunes[2] = "Beware of temptation; stay true to yourself.";
        fortunes[3] = "A formidable challenge awaits you.";
        fortunes[4] = "Adventure lies in a place you know well.";
    } else if (strcmp(color, "Blue") == 0) {
        fortunes[0] = "Calm waters bring good fortune.";
        fortunes[1] = "Trust your intuition; it will not lead you astray.";
        fortunes[2] = "Happiness is coming from unexpected places.";
        fortunes[3] = "Your creativity will blossom like a flower.";
        fortunes[4] = "Be open to change; it will bring you peace.";
    } else if (strcmp(color, "Green") == 0) {
        fortunes[0] = "Growth is on the horizon; embrace it.";
        fortunes[1] = "Opportunities flourish around you.";
        fortunes[2] = "Health and vitality will be yours.";
        fortunes[3] = "Nurture your relationships; they will thrive.";
        fortunes[4] = "Nature is speaking to you; listen closely.";
    } else if (strcmp(color, "Yellow") == 0) {
        fortunes[0] = "Joy is your companion; let it shine.";
        fortunes[1] = "A burst of inspiration will come your way.";
        fortunes[2] = "Optimism will open doors for you.";
        fortunes[3] = "Your laughter will become a powerful tool.";
        fortunes[4] = "A message from afar will bring good news.";
    } else {
        fortunes[0] = "The universe is a canvas awaiting your touch.";
        fortunes[1] = "Your destiny is still unwritten; make it vivid.";
        fortunes[2] = "In the chaos, find your unique path.";
        fortunes[3] = "Mystery surrounds you; find intrigue in the unknown.";
        fortunes[4] = "Every color is your companion; embrace them all.";
    }
    
    printf("\nYour fortune: %s\n", fortunes[index]);
}

int main() {
    display_welcome_message();
    
    ask_question();
    char* color = get_favorite_color();
    choose_fortune(color);
    
    printf("\nThank you for consulting the Mystical Fortune Teller!\n");
    printf("May your path be illuminated with clarity and joy.\n");
    
    return 0;
}