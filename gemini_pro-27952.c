//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C_NOT_STRONG_CHAR '-'
#define C_STRONG_CHAR '+'
#define C_VERY_STRONG_CHAR '*'
#define C_INCREDIBLY_STRONG_CHAR '#'
#define C_CIPHER_SHIFT (5)

typedef struct
{
    int c_strength_status:8;
    int c_incorrect_status:8;
}c_password_strength_status_t;

typedef struct
{
    int c_letter_upper_case_index:8;
    int c_letter_lower_case_index:8;
    int c_digit_index:8;
    int c_special_char_index:8;
}c_password_indexes_t;

typedef struct
{
    c_password_strength_status_t c_strength_status;
    c_password_indexes_t c_indexes;
    int c_length;
    char c_password[0];
}c_password_t;

static int strength_index(char c_char)
{
    if(c_char >= 'A' && c_char <= 'Z')
        return 1;
    if(c_char >= 'a' && c_char <= 'z')
        return -1;
    if(c_char >= '0' && c_char <= '9')
        return 0;
    return -2;
}

static void password_process(c_password_t* pc_password)
{
    int i_ctr;
    c_password_strength_status_t* pc_password_strength_status = &pc_password->c_strength_status;
    c_password_indexes_t* pc_password_indexes = &pc_password->c_indexes;
    for(i_ctr = 0; i_ctr < pc_password->c_length; i_ctr++)
    {
        int i_strength_index = strength_index(pc_password->c_password[i_ctr]);
        if(i_strength_index == pc_password_indexes->c_letter_upper_case_index)
        {
            pc_password_strength_status->c_strength_status |= (1 << C_CIPHER_SHIFT);
            pc_password_strength_status->c_incorrect_status &= ~(1 << C_CIPHER_SHIFT);
        }
        else
        {
            if(!(pc_password_strength_status->c_strength_status & (1 << C_CIPHER_SHIFT)))
            {
                pc_password_strength_status->c_strength_status |= (1 << C_CIPHER_SHIFT);
                pc_password_strength_status->c_incorrect_status |= (1 << C_CIPHER_SHIFT);
            }
        }

        if(i_strength_index == pc_password_indexes->c_letter_lower_case_index)
        {
            pc_password_strength_status->c_strength_status |= (1 << (C_CIPHER_SHIFT + 1));
            pc_password_strength_status->c_incorrect_status &= ~(1 << (C_CIPHER_SHIFT + 1));
        }
        else
        {
            if(!(pc_password_strength_status->c_strength_status & (1 << (C_CIPHER_SHIFT + 1))))
            {
                pc_password_strength_status->c_strength_status |= (1 << (C_CIPHER_SHIFT + 1));
                pc_password_strength_status->c_incorrect_status |= (1 << (C_CIPHER_SHIFT + 1));
            }
        }

        if(i_strength_index == pc_password_indexes->c_digit_index)
        {
            pc_password_strength_status->c_strength_status |= (1 << (C_CIPHER_SHIFT + 2));
            pc_password_strength_status->c_incorrect_status &= ~(1 << (C_CIPHER_SHIFT + 2));
        }
        else
        {
            if(!(pc_password_strength_status->c_strength_status & (1 << (C_CIPHER_SHIFT + 2))))
            {
                pc_password_strength_status->c_strength_status |= (1 << (C_CIPHER_SHIFT + 2));
                pc_password_strength_status->c_incorrect_status |= (1 << (C_CIPHER_SHIFT + 2));
            }
        }

        if(i_strength_index == pc_password_indexes->c_special_char_index)
        {
            pc_password_strength_status->c_strength_status |= (1 << (C_CIPHER_SHIFT + 3));
            pc_password_strength_status->c_incorrect_status &= ~(1 << (C_CIPHER_SHIFT + 3));
        }
        else
        {
            if(!(pc_password_strength_status->c_strength_status & (1 << (C_CIPHER_SHIFT + 3))))
            {
                pc_password_strength_status->c_strength_status |= (1 << (C_CIPHER_SHIFT + 3));
                pc_password_strength_status->c_incorrect_status |= (1 << (C_CIPHER_SHIFT + 3));
            }
        }
    }
}

static int password_strength_check(c_password_t* pc_password)
{
    c_password_strength_status_t* pc_password_strength_status = &pc_password->c_strength_status;
    pc_password->c_length = strlen(pc_password->c_password);
    if(pc_password->c_length >= 8)
    {
        pc_password_strength_status->c_strength_status |= (1 << C_CIPHER_SHIFT);
        password_process(pc_password);
        if(pc_password_strength_status->c_incorrect_status)
        {
            return 0;
        }
        else
        {
            if(pc_password_strength_status->c_strength_status & (0x0F << C_CIPHER_SHIFT))
                return 1;
            else
                return 0;
        }
    }
    else
    {
        return 0;
    }
}

static char* password_strength_status(c_password_t* pc_password)
{
    switch(password_strength_check(pc_password))
    {
        case 0: return "Weak";
        case 1: return "Strong";
        default: return "Very Strong";
    }
}

int main(int argc, char* argv[])
{
    c_password_t c_password;
    c_password.c_indexes.c_letter_upper_case_index = 1;
    c_password.c_indexes.c_letter_lower_case_index = -1;
    c_password.c_indexes.c_digit_index = 0;
    c_password.c_indexes.c_special_char_index = -2;
    if(argc > 1)
    {
        strcpy(c_password.c_password, argv[1]);
        printf("Strength: %s\n", password_strength_status(&c_password));
    }

    return 0;
}