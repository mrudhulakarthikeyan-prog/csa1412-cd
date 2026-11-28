#include <stdio.h>
#include <string.h>

int main()
{
    int n, i, j;
    char lhs[20][20], rhs[20][50];
    int live[20] = {0};
    char required[20];

    printf("Enter number of statements: ");
    scanf("%d", &n);

    printf("\nEnter statements in the form: variable expression\n");

    for (i = 0; i < n; i++)
    {
        printf("Statement %d: ", i + 1);
        scanf("%s %s", lhs[i], rhs[i]);
    }

    printf("\nEnter the final required variable: ");
    scanf("%s", required);

    /* Find the statement producing the required variable */
    for (i = 0; i < n; i++)
    {
        if (strcmp(lhs[i], required) == 0)
        {
            live[i] = 1;
            break;
        }
    }

    /* Find statements required to calculate live statements */
    for (i = n - 1; i >= 0; i--)
    {
        if (live[i])
        {
            for (j = 0; j < n; j++)
            {
                if (strcmp(rhs[i], lhs[j]) == 0)
                {
                    live[j] = 1;
                }
            }
        }
    }

    printf("\nOriginal Code:\n");

    for (i = 0; i < n; i++)
    {
        printf("%s = %s\n", lhs[i], rhs[i]);
    }

    printf("\nAfter Dead Code Elimination:\n");

    for (i = 0; i < n; i++)
    {
        if (live[i])
        {
            printf("%s = %s\n", lhs[i], rhs[i]);
        }
    }

    return 0;
}