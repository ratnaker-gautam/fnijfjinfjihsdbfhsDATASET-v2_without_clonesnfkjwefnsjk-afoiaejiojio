//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100
#define MAX_DATE_STR 50

void convert_date(char *input, char *output) {
    // Here we go, the magic date converting factory!
    if (strstr(input, "tomorrow")) {
        strcpy(output, "The day after today is ");
    } else if (strstr(input, "today")) {
        strcpy(output, "Today is ");
    } else if (strstr(input, "yesterday")) {
        strcpy(output, "The day before today was ");
    } else {
        strcpy(output, "Sorry, I can't understand this date. I'm just a silly program!");
        return;
    }

    // Let the fun begin! Assuming today's date is "2023-10-04"
    strcat(output, "2023-10-05.");
}

void check_for_sarcasm(char *input) {
    if (strstr(input, "forever")) {
        printf("You do realize 'forever' is not a date, right? 😂\n");
    } else if (strstr(input, "next week")) {
        printf("Next week? You clever time traveler!🕒\n");
    } else if (strstr(input, "5 minutes")) {
        printf("Can I have a coffee break first? A second? A microsecond? ☕\n");
    }
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_DATE_STR];

    printf("Welcome to the Wacky Date Converter! 🎉\n");
    printf("Please type a date like 'today', 'tomorrow', or 'yesterday': \n");
    
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    check_for_sarcasm(input); // Checking for sarcasm, 'cause why not?

    // Convert the date
    convert_date(input, output);

    // Respond with style!
    printf("%s\n", output);
    printf("Thanks for participating in today's time warp! Feel free to ask me again... if you dare! 👻\n");
    
    return 0;
}