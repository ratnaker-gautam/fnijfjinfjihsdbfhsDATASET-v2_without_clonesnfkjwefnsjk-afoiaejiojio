//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Recursive function to generate a fortune
void generate_fortune() {
    char* fortune = NULL;
    fortune = malloc(sizeof(char) * 100);

    srand(time(0));
    int random_number = rand() % 100;

    // Randomly select a fortune
    switch (random_number) {
        case 0:
            strcpy(fortune, "Your future is bright!");
            break;
        case 1:
            strcpy(fortune, "You will find love soon!");
            break;
        case 2:
            strcpy(fortune, "You will achieve great success!");
            break;
        case 3:
            strcpy(fortune, "You will be wealthy beyond your wildest dreams!");
            break;
        case 4:
            strcpy(fortune, "You will have a long and happy life!");
            break;
        case 5:
            strcpy(fortune, "Your luck will change soon!");
            break;
        case 6:
            strcpy(fortune, "You will have a great adventure!");
            break;
        case 7:
            strcpy(fortune, "You will meet your soulmate!");
            break;
        case 8:
            strcpy(fortune, "You will travel to exotic places!");
            break;
        case 9:
            strcpy(fortune, "You will have a successful career!");
            break;
        case 10:
            strcpy(fortune, "Your family and friends will always be there for you!");
            break;
        case 11:
            strcpy(fortune, "You will overcome any obstacle!");
            break;
        case 12:
            strcpy(fortune, "You will be surrounded by love and happiness!");
            break;
        case 13:
            strcpy(fortune, "You will find peace and contentment!");
            break;
        case 14:
            strcpy(fortune, "You will have a fulfilling life!");
            break;
        case 15:
            strcpy(fortune, "Your hard work will pay off!");
            break;
        case 16:
            strcpy(fortune, "You will find your true calling!");
            break;
        case 17:
            strcpy(fortune, "You will make a positive impact on the world!");
            break;
        case 18:
            strcpy(fortune, "You will have a long and prosperous life!");
            break;
        case 19:
            strcpy(fortune, "You will achieve your dreams!");
            break;
        case 20:
            strcpy(fortune, "You will find true love!");
            break;
        case 21:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 22:
            strcpy(fortune, "You will be successful in everything you do!");
            break;
        case 23:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 24:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 25:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 26:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 27:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 28:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 29:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 30:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 31:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 32:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 33:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 34:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 35:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 36:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 37:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 38:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 39:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 40:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 41:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 42:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 43:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 44:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 45:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 46:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 47:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 48:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 49:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 50:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 51:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 52:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 53:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 54:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 55:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 56:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 57:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 58:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 59:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 60:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 61:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 62:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 63:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 64:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 65:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 66:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 67:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 68:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 69:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 70:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 71:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 72:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 73:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 74:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 75:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 76:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 77:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 78:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 79:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 80:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 81:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 82:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 83:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 84:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 85:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 86:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 87:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 88:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 89:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 90:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 91:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 92:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 93:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 94:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 95:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 96:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 97:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 98:
            strcpy(fortune, "You will have a great sense of humor!");
            break;
        case 99:
            strcpy(fortune, "You will have a great sense of adventure!");
            break;
        case 100:
            strcpy(fortune, "Your future is bright!");
            break;
        default:
            strcpy(fortune, "Something went wrong - please try again!");
            break;
    }
    printf("Your fortune is: %s\n", fortune);
    free(fortune);
}

int main() {
    generate_fortune();
    return 0;
}