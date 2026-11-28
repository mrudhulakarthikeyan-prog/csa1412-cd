#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char input[100];
int pos = 0;

void E();
void E1();
void T();
void T1();
void F();

void error()
{
    printf("\nInvalid Expression!\n");
    exit(0);
}

void match(char c)
{
    if (input[pos] == c)
        pos++;
    else
        error();
}

/* E -> T E' */
void E()
{
    T();
    E1();
}

/* E' -> + T E' | epsilon */
void E1()
{
    if (input[pos] == '+')
    {
        match('+');
        T();
        E1();
    }
}

/* T -> F T' */
void T()
{
    F();
    T1();
}

/* T' -> * F T' | epsilon */
void T1()
{
    if (input[pos] == '*')
    {
        match('*');
        F();
        T1();
    }
}

/* F -> (E) | id */
void F()
{
    if (isalpha(input[pos]))
    {
        while (isalnum(input[pos]))
            pos++;
    }
    else if (input[pos] == '(')
    {
        match('(');
        E();
        match(')');
    }
    else
    {
        error();
    }
}

int main()
{
    printf("RECURSIVE DESCENT PARSING\n");

    printf("Grammar:\n");
    printf("E -> TE'\n");
    printf("E' -> +TE' | epsilon\n");
    printf("T -> FT'\n");
    printf("T' -> *FT' | epsilon\n");
    printf("F -> (E) | id\n");

    printf("\nEnter an expression: ");
    scanf("%99s", input);

    E();

    if (input[pos] == '\0')
        printf("\nValid Expression!\n");
    else
        printf("\nInvalid Expression!\n");

    return 0;
}