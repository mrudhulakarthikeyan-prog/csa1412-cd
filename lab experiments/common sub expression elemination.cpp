#include <stdio.h>
#include <string.h>

struct Expression
{
    char op1[20], op[5], op2[20];
};

int main()
{
    struct Expression e[20];
    int n, i, j, found;

    printf("Enter number of expressions: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        printf("Enter expression %d (operand operator operand): ", i + 1);
        scanf("%s %s %s", e[i].op1, e[i].op, e[i].op2);
    }

    printf("\nIntermediate Code:\n");

    for(i = 0; i < n; i++)
    {
        printf("t%d = %s %s %s\n",
               i + 1, e[i].op1, e[i].op, e[i].op2);
    }

    printf("\nAfter Common Subexpression Elimination:\n");

    for(i = 0; i < n; i++)
    {
        found = 0;

        for(j = 0; j < i; j++)
        {
            if(strcmp(e[i].op, e[j].op) == 0 &&
               ((strcmp(e[i].op1, e[j].op1) == 0 &&
                 strcmp(e[i].op2, e[j].op2) == 0) ||
                (strcmp(e[i].op1, e[j].op2) == 0 &&
                 strcmp(e[i].op2, e[j].op1) == 0)))
            {
                found = 1;
                printf("t%d = t%d (Common expression eliminated)\n",
                       i + 1, j + 1);
                break;
            }
        }

        if(!found)
        {
            printf("t%d = %s %s %s\n",
                   i + 1, e[i].op1, e[i].op, e[i].op2);
        }
    }

    return 0;
}