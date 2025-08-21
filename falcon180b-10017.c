//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

//function to capitalize the first letter of a string
void capitalize(char* str) {
    str[0] = toupper(str[0]);
}

//function to print a fortune
void print_fortune(int fortune_number) {
    switch (fortune_number) {
        case 1:
            printf("Thou shalt find true love within the fortnight.\n");
            break;
        case 2:
            printf("A great journey awaits thee in the coming days.\n");
            break;
        case 3:
            printf("Beware of false friends who seek to do thee harm.\n");
            break;
        case 4:
            printf("Thou shalt receive a bountiful harvest this season.\n");
            break;
        case 5:
            printf("Thy wit and charm shall win thee many admirers.\n");
            break;
        case 6:
            printf("A dark cloud looms on the horizon, tread carefully.\n");
            break;
        case 7:
            printf("Thou shalt be blessed with good health and long life.\n");
            break;
        case 8:
            printf("An unexpected windfall shall come thy way.\n");
            break;
        case 9:
            printf("Thou shalt overcome thy greatest fear in due time.\n");
            break;
        case 10:
            printf("A wise mentor shall guide thee on thy path.\n");
            break;
        default:
            printf("The spirits are unclear, thy fortune remains unknown.\n");
            break;
    }
}

//function to generate a random fortune
int generate_fortune() {
    return rand() % 10 + 1;
}

int main() {
    srand(time(NULL)); //initialize random number generator with current time
    printf("Welcome, noble traveler! I am the Automated Fortune Teller.\n");
    printf("What dost thou seek? A glimpse into thy future, perhaps?\n");
    char input[100];
    fgets(input, sizeof(input), stdin); //read user input
    capitalize(input); //capitalize first letter of input
    if (strcmp(input, "Fortune") == 0) {
        int fortune_number = generate_fortune();
        print_fortune(fortune_number);
    } else {
        printf("I'm sorry, I cannot fulfill that request. Try asking for a fortune.\n");
    }
    return 0;
}