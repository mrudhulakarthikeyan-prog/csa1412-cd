#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 300
#define ROWS 100
#define COLS 300

typedef struct Node
{
    char label[40];
    double val;
    int hasVal;
    int count;
    struct Node *child[3];
} Node;

char grammar[20][50];
char input[MAX];
char start[10];

int n, pos = 0;
char screen[ROWS][COLS];

Node *create(const char *s, double v, int flag)
{
    Node *p = (Node *)malloc(sizeof(Node));

    strcpy(p->label, s);
    p->val = v;
    p->hasVal = flag;
    p->count = 0;

    return p;
}

void add(Node *p, Node *c)
{
    if (p->count < 3)
        p->child[p->count++] = c;
}

int hasRule(const char *rule)
{
    int i, j, k;
    char temp[50];

    for (i = 0; i < n; i++)
    {
        k = 0;

        for (j = 0; grammar[i][j]; j++)
        {
            if (!isspace((unsigned char)grammar[i][j]))
                temp[k++] = grammar[i][j];
        }

        temp[k] = '\0';

        if (strcmp(temp, rule) == 0)
            return 1;
    }

    return 0;
}

void skipSpaces()
{
    while (isspace((unsigned char)input[pos]))
        pos++;
}

Node *E();
Node *T();
Node *F();

Node *F()
{
    Node *f;
    char number[40];
    char *end;
    double value;

    skipSpaces();

    if (input[pos] == '(')
    {
        if (!hasRule("F->(E)"))
        {
            printf("Missing production F->(E)\n");
            exit(1);
        }

        pos++;

        Node *e = E();

        skipSpaces();

        if (input[pos] != ')')
        {
            printf("Missing closing bracket!\n");
            exit(1);
        }

        pos++;

        f = create("F", e->val, 1);

        add(f, create("(", 0, 0));
        add(f, e);
        add(f, create(")", 0, 0));

        return f;
    }

    if (isdigit((unsigned char)input[pos]) ||
        input[pos] == '.')
    {
        if (!hasRule("F->num"))
        {
            printf("Missing production F->num\n");
            exit(1);
        }

        value = strtod(input + pos, &end);

        if (end == input + pos)
        {
            printf("Invalid number!\n");
            exit(1);
        }

        pos = (int)(end - input);

        sprintf(number, "%.2lf", value);

        f = create("F", value, 1);
        add(f, create(number, value, 0));

        return f;
    }

    printf("Invalid expression!\n");
    exit(1);

    return NULL;
}

Node *T()
{
    Node *left = F();
    Node *right;
    Node *t;
    char op;
    double value;

    while (1)
    {
        skipSpaces();
        op = input[pos];

        if (op != '*' && op != '/')
            break;

        if (op == '*' && !hasRule("T->T*F"))
        {
            printf("Missing production T->T*F\n");
            exit(1);
        }

        if (op == '/' && !hasRule("T->T/F"))
        {
            printf("Missing production T->T/F\n");
            exit(1);
        }

        pos++;

        right = F();

        if (op == '/' && right->val == 0)
        {
            printf("Division by zero!\n");
            exit(1);
        }

        value = (op == '*') ?
                left->val * right->val :
                left->val / right->val;

        t = create("T", value, 1);

        add(t, left);
        add(t, create(op == '*' ? "*" : "/", 0, 0));
        add(t, right);

        left = t;
    }

    if (strcmp(left->label, "T") != 0)
    {
        if (!hasRule("T->F"))
        {
            printf("Missing production T->F\n");
            exit(1);
        }

        t = create("T", left->val, 1);
        add(t, left);

        return t;
    }

    return left;
}

Node *E()
{
    Node *left = T();
    Node *right;
    Node *e;
    char op;
    double value;

    while (1)
    {
        skipSpaces();
        op = input[pos];

        if (op != '+' && op != '-')
            break;

        if (op == '+' && !hasRule("E->E+T"))
        {
            printf("Missing production E->E+T\n");
            exit(1);
        }

        if (op == '-' && !hasRule("E->E-T"))
        {
            printf("Missing production E->E-T\n");
            exit(1);
        }

        pos++;

        right = T();

        value = (op == '+') ?
                left->val + right->val :
                left->val - right->val;

        e = create("E", value, 1);

        add(e, left);
        add(e, create(op == '+' ? "+" : "-", 0, 0));
        add(e, right);

        left = e;
    }

    if (strcmp(left->label, "E") != 0)
    {
        if (!hasRule("E->T"))
        {
            printf("Missing production E->T\n");
            exit(1);
        }

        e = create("E", left->val, 1);
        add(e, left);

        return e;
    }

    return left;
}

/* Calculate subtree width */

int width(Node *p)
{
    int i, total = 0;
    int own;

    char label[60];

    if (p->hasVal)
        sprintf(label, "%s [val=%.2lf]", p->label, p->val);
    else
        strcpy(label, p->label);

    own = (int)strlen(label);

    if (p->count == 0)
        return own + 2;

    for (i = 0; i < p->count; i++)
        total += width(p->child[i]);

    total += (p->count - 1) * 2;

    return total > own ? total : own;
}

/* Print text on screen */

void putText(int x, int y, const char *s)
{
    int i;

    for (i = 0; s[i] != '\0'; i++)
    {
        if (x + i >= 0 && x + i < COLS &&
            y >= 0 && y < ROWS)
            screen[y][x + i] = s[i];
    }
}

/* Draw tree recursively */

void draw(Node *p, int left, int y)
{
    int i, total, current;
    int w, childLeft, center;
    char label[60];

    if (p == NULL || y >= ROWS - 4)
        return;

    w = width(p);
    center = left + w / 2;

    if (p->hasVal)
        sprintf(label, "%s [val=%.2lf]", p->label, p->val);
    else
        strcpy(label, p->label);

    putText(center - (int)strlen(label) / 2, y, label);

    if (p->count == 0)
        return;

    total = 0;

    for (i = 0; i < p->count; i++)
        total += width(p->child[i]);

    total += (p->count - 1) * 2;

    current = left + (w - total) / 2;

    for (i = 0; i < p->count; i++)
    {
        int cw = width(p->child[i]);
        int cc = current + cw / 2;

        if (y + 1 < ROWS)
        {
            if (cc < center)
                screen[y + 1][cc] = '/';
            else if (cc > center)
                screen[y + 1][cc] = '\\';
            else
                screen[y + 1][cc] = '|';
        }

        draw(p->child[i], current, y + 3);

        current += cw + 2;
    }
}

int main()
{
    int i, j;
    Node *root;

    printf("\nANNOTATED PARSE TREE GENERATOR\n");
    printf("==============================\n");

    printf("\nEnter number of productions: ");
    scanf("%d", &n);

    if (n <= 0 || n > 20)
    {
        printf("Invalid number of productions!\n");
        return 1;
    }

    printf("\nEnter grammar productions:\n");

    for (i = 0; i < n; i++)
        scanf("%49s", grammar[i]);

    printf("\nEnter start symbol: ");
    scanf("%9s", start);

    if (strcmp(start, "E") != 0 ||
        !hasRule("E->E+T") ||
        !hasRule("E->T") ||
        !hasRule("T->T*F") ||
        !hasRule("T->F") ||
        !hasRule("F->num"))
    {
        printf("\nUnsupported grammar!\n");
        printf("Use the arithmetic grammar supported by this program.\n");
        return 1;
    }

    printf("\nEnter input expression: ");
    scanf("%299s", input);

    root = E();

    skipSpaces();

    if (input[pos] != '\0')
    {
        printf("\nInvalid expression!\n");
        return 1;
    }

    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            screen[i][j] = ' ';

    draw(root, 0, 1);

    printf("\n\nANNOTATED PARSE TREE\n");
    printf("====================\n\n");

    for (i = 0; i < ROWS; i++)
    {
        for (j = COLS - 1; j >= 0; j--)
            if (screen[i][j] != ' ')
                break;

        if (j >= 0)
        {
            screen[i][j + 1] = '\0';
            printf("%s\n", screen[i]);
        }
    }

    printf("\nFinal Result = %.2lf\n", root->val);

    return 0;
}
