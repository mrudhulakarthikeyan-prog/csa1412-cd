#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char exp[100], stack[100], post[100];
    char val[100][20], a[20], b[20], t[20];
    int ch, i, j=0, top=-1, n=0, temp=1;
    char op;

    printf("1. Three Address Code\n");
    printf("2. Assembly Code\n");
    printf("Enter choice: ");
    scanf("%d", &ch);

    printf("Enter expression: ");
    scanf("%s", exp);

    if(ch!=1 && ch!=2) {
        printf("Invalid choice");
        return 0;
    }

    for(i=0; exp[i]; i++) {
        if(isalnum(exp[i])) post[j++]=exp[i];
        else if(exp[i]=='(') stack[++top]=exp[i];
        else if(exp[i]==')') {
            while(top>=0 && stack[top]!='(')
                post[j++]=stack[top--];
            top--;
        }
        else {
            while(top>=0 && stack[top]!='(' &&
                (stack[top]=='*' || stack[top]=='/' ||
                ((exp[i]=='+' || exp[i]=='-') &&
                (stack[top]=='+' || stack[top]=='-'))))
                post[j++]=stack[top--];
            stack[++top]=exp[i];
        }
    }

    while(top>=0) post[j++]=stack[top--];
    post[j]='\0';

    printf("\n%s\n", ch==1 ? "THREE ADDRESS CODE:" : "ASSEMBLY CODE:");

    for(i=0; post[i]; i++) {
        if(isalnum(post[i])) {
            val[n][0]=post[i];
            val[n++][1]='\0';
        }
        else {
            op=post[i];
            strcpy(b,val[--n]);
            strcpy(a,val[--n]);
            sprintf(t,"t%d",temp++);

            if(ch==1)
                printf("%s = %s %c %s\n",t,a,op,b);
            else {
                printf("MOV R0, %s\n",a);
                if(op=='+') printf("ADD R0, %s\n",b);
                if(op=='-') printf("SUB R0, %s\n",b);
                if(op=='*') printf("MUL R0, %s\n",b);
                if(op=='/') printf("DIV R0, %s\n",b);
                printf("MOV %s, R0\n",t);
            }

            strcpy(val[n],t);
            n++;
        }
    }

    return 0;
}
