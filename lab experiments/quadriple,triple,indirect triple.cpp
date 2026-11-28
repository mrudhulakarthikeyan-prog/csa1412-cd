#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char postfix[MAX][30];
char operators[MAX];
int pcount = 0;
int top = -1;

char op[MAX][5];
char arg1[MAX][30];
char arg2[MAX][30];
char result[MAX][30];

int count = 0;

/* Operator precedence */

int precedence(char c)
{
    if (c == '^')
        return 3;

    if (c == '*' || c == '/')
        return 2;

    if (c == '+' || c == '-')
        return 1;

    return 0;
}

/* Convert infix expression into postfix */

void convertToPostfix(char expression[])
{
    int i = 0;
    char token[30];
    int j;

    while (expression[i] != '\0')
    {
        if (isspace((unsigned char)expression[i]))
        {
            i++;
            continue;
        }

        if (isalnum((unsigned char)expression[i]) ||
            expression[i] == '_')
        {
            j = 0;

            while (isalnum((unsigned char)expression[i]) ||
                   expression[i] == '_')
            {
                token[j++] = expression[i++];
            }

            token[j] = '\0';

            strcpy(postfix[pcount++], token);
        }

        else if (expression[i] == '(')
        {
            operators[++top] = expression[i++];
        }

        else if (expression[i] == ')')
        {
            while (top >= 0 && operators[top] != '(')
            {
                token[0] = operators[top--];
                token[1] = '\0';

                strcpy(postfix[pcount++], token);
            }

            if (top >= 0)
                top--;

            i++;
        }

        else if (strchr("+-*/^", expression[i]))
        {
            char current = expression[i];

            while (top >= 0 &&
                   operators[top] != '(' &&
                   (precedence(operators[top]) >
                    precedence(current) ||
                    (precedence(operators[top]) ==
                     precedence(current) &&
                     current != '^')))
            {
                token[0] = operators[top--];
                token[1] = '\0';

                strcpy(postfix[pcount++], token);
            }

            operators[++top] = current;
            i++;
        }

        else
        {
            printf("\nInvalid character in expression!\n");
            exit(1);
        }
    }

    while (top >= 0)
    {
        if (operators[top] == '(')
        {
            printf("Invalid parentheses!\n");
            exit(1);
        }

        token[0] = operators[top--];
        token[1] = '\0';

        strcpy(postfix[pcount++], token);
    }
}

/* Generate intermediate code */

void generateCode()
{
    char stack[MAX][30];
    char a[30], b[30], temp[30];
    int t = -1;
    int i, tempNo = 1;

    for (i = 0; i < pcount; i++)
    {
        if (strlen(postfix[i]) == 1 &&
            strchr("+-*/^", postfix[i][0]) != NULL)
        {
            if (t < 1)
            {
                printf("Invalid expression!\n");
                exit(1);
            }

            strcpy(b, stack[t--]);
            strcpy(a, stack[t--]);

            strcpy(op[count], postfix[i]);
            strcpy(arg1[count], a);
            strcpy(arg2[count], b);

            sprintf(temp, "t%d", tempNo++);

            strcpy(result[count], temp);

            strcpy(stack[++t], temp);

            count++;
        }
        else
        {
            strcpy(stack[++t], postfix[i]);
        }
    }

    if (t != 0 || count == 0)
    {
        printf("Invalid expression!\n");
        exit(1);
    }
}

/* Display postfix */

void displayPostfix()
{
    int i;

    printf("\nPOSTFIX EXPRESSION\n");

    for (i = 0; i < pcount; i++)
        printf("%s ", postfix[i]);

    printf("\n");
}

/* Display quadruples */

void displayQuadruples()
{
    int i;

    printf("\n\nQUADRUPLES TABLE\n");

    printf("------------------------------------------\n");
    printf("No.\tOp\tArg1\tArg2\tResult\n");
    printf("------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("(%d)\t%s\t%s\t%s\t%s\n",
               i, op[i], arg1[i],
               arg2[i], result[i]);
    }
}

/* Replace temporary variables with triple references */

void getTripleArg(char *source, char *destination, int limit)
{
    int i;

    strcpy(destination, source);

    for (i = 0; i < limit; i++)
    {
        if (strcmp(source, result[i]) == 0)
        {
            sprintf(destination, "(%d)", i);
            return;
        }
    }
}

/* Display triples */

void displayTriples()
{
    int i;
    char a[30], b[30];

    printf("\n\nTRIPLES TABLE\n");

    printf("----------------------------------\n");
    printf("No.\tOp\tArg1\tArg2\n");
    printf("----------------------------------\n");

    for (i = 0; i < count; i++)
    {
        getTripleArg(arg1[i], a, i);
        getTripleArg(arg2[i], b, i);

        printf("(%d)\t%s\t%s\t%s\n",
               i, op[i], a, b);
    }
}

/* Display indirect triples and mapping */

void displayIndirectTriples()
{
    int i;
    char a[30], b[30];

    printf("\n\nINDIRECT TRIPLES TABLE\n");

    printf("----------------------------------\n");
    printf("No.\tOp\tArg1\tArg2\n");
    printf("----------------------------------\n");

    for (i = 0; i < count; i++)
    {
        getTripleArg(arg1[i], a, i);
        getTripleArg(arg2[i], b, i);

        if (a[0] == '(')
            sprintf(a, "(%d)", atoi(a + 1) + 40);

        if (b[0] == '(')
            sprintf(b, "(%d)", atoi(b + 1) + 40);

        printf("(%d)\t%s\t%s\t%s\n",
               i + 40, op[i], a, b);
    }

    printf("\n\nMAPPING TABLE\n");

    printf("----------------------------------\n");
    printf("Triple No.\tLocation\n");
    printf("----------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("(%d)\t\t(%d)\n",
               i, i + 40);
    }
}

/* Main function */

int main()
{
    char expression[MAX];

    printf("\nINTERMEDIATE CODE GENERATION\n");
    printf("============================\n");

    printf("\nEnter arithmetic expression: ");

    fgets(expression, sizeof(expression), stdin);

    convertToPostfix(expression);

    generateCode();

    displayPostfix();

    displayQuadruples();

    displayTriples();

    displayIndirectTriples();

    printf("\n\nIntermediate Code Generated Successfully!\n");

    return 0;
}
