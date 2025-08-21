//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count words in a string
int countWords(char* str) {
    int count = 0;
    char* token = strtok(str, ",.?!;:");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count words recursively
int countWordsRecursive(char* str) {
    int count = 0;
    char* token = strtok(str, ",.?!;:");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count words in a file
int countWordsInFile(FILE* file) {
    char ch;
    int count = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            count++;
        }
    }
    return count;
}

int main() {
    char* str1 = "The quick brown fox jumps over the lazy dog.";
    char* str2 = "To be or not to be, that is the question: Whether 'tis nobler in the mind to suffer The slings and arrows of outrageous fortune, Or to take arms against a sea of troubles, And by opposing end them? To die: to sleep; No more; and by a sleep to say we end The heart-ache and the thousand natural shocks That flesh is heir to, 'tis a consummation Devoutly to be wish'd. To die, to sleep; To sleep: perchance to dream: ay, there's the rub; For in that sleep of death what dreams may come When we have shuffled off this mortal coil, Must give us pause: there's the respect That makes calamity of so long life; For who would bear the whips and scorns of time, The oppressor's wrong, the proud man's contumely, The pangs of despised love, the law's delay, The insolence of office and the spurns That patient merit of th' unworthy takes, When he himself might his quietus make With a bare bodkin? Who would fardels bear, To grunt and sweat under a weary life, But that the dread of something after death, The undiscover'd country from whose bourn No traveller returns, puzzles the will And makes us rather bear those ills we have Than fly to others that we know not of? Thus conscience does make cowards of us all; And thus the native hue of resolution Is sicklied o'er with the pale cast of thought, And enterprises of great pitch and moment With this regard their currents turn awry, And lose the name of action.--Soft you now! The fair Ophelia! Nymph, in thy orisons Be all my sins remember'd.";
    char* str3 = "This is a test sentence.";
    int count1 = countWords(str1);
    int count2 = countWordsRecursive(str2);
    int count3 = countWordsInFile(stdin);
    printf("The number of words in '%s' is %d.\n", str1, count1);
    printf("The number of words in '%s' is %d.\n", str2, count2);
    printf("The number of words in the input file is %d.\n", count3);
    return 0;
}