//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <linux/fs.h>
#include <linux/i2c-dev.h>
#include <time.h>

#define PASS_LEN 20
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN "\033[1;36m"
#define NORMAL "\033[0m"
#define BEEP "\07"

int main() {
    char pass[PASS_LEN + 1];
    int strength;

    printf(CYAN "\n---------------------------------------------------\n");
    printf(CYAN "|                  PASSWORD CHECKER             |\n");
    printf(CYAN "|                    v1.0                      |\n");
    printf(CYAN "|                                               |\n");
    printf(CYAN "---------------------------------------------------\n" NORMAL);

    printf(MAGENTA "\nEnter your " BLUE "h4x0r p@ssw0rd" MAGENTA ": " NORMAL);
    fgets(pass, PASS_LEN, stdin);
    pass[strcspn(pass, "\n")] = '\0';

    strength = check_password_strength(pass);

    if (strength == 0) {
        printf(RED "\n" BEEP "ERROR" BEEP ": Your " BLUE "p@ssw0rd" RED " is too weak!" NORMAL "\n");
        printf("Try something more " YELLOW "s3cUr3" RED " or use our " CYAN "h@x0r t00lz" RED "!\n");
    } else {
        printf(GREEN "\n" BEEP "C0ngr@tul4t10n$" BEEP "! Your " BLUE "p@ssw0rd" GREEN " is strong!" NORMAL "\n");
    }

    return 0;
}

int check_password_strength(char *password) {
    int length = strlen(password);
    int has_digit = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
        }
        if (isupper(password[i])) {
            has_upper = 1;
        }
        if (islower(password[i])) {
            has_lower = 1;
        }
        if (!isalnum(password[i])) {
            has_special = 1;
        }
    }

    if (length >= 12 &&
        has_digit &&
        has_upper &&
        has_lower &&
        has_special) {
        return 2;
    } else if (length >= 8 &&
               (has_digit || has_upper || has_lower)) {
        return 1;
    } else {
        return 0;
    }
}