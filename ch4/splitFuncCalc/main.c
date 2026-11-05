/**
 * main.c - reverse polish calculator
 * Contains main(), push() and pop().
 * sp and val[] are defined in vars.c, so they are declared with extern here.
 *
 * Input is given on a single line and the result is printed on '\n'.
 * e.g.: 10 10 + 100 + 2 *
 **/
#include <stdio.h>
#include <stdlib.h>
#include "calc.h"

extern int sp;      /* stack pointer (defined in vars.c) */
extern double val[]; /* value stack   (defined in vars.c) */

/* reverse polish calculator */
int main(void)
{
    int type;
    double op2;
    char s[MAXOP];

    while ((type = getop(s)) != EOF)
    {
        switch (type)
        {
        case NUMBER:
            push(atof(s));
            break;
        case '+':
            push(pop() + pop());
            break;
        case '*':
            push(pop() * pop());
            break;
        case '-':
            op2 = pop();
            push(pop() - op2);
            break;
        case '/':
            op2 = pop();
            if (op2 != 0.0)
                push(pop() / op2);
            else
                printf("error: zero divisor\n");
            break;
        case '\n':
            printf("\t%.8g\n", pop());
            break;
        default:
            printf("error: unknown command %s\n", s);
            break;
        }
    }
    return 0;
}

/* push : push f onto value stack */
void push(double f)
{
    if (sp < MAXVAL)
        val[sp++] = f;
    else
        printf("error: stack full, can't push %g\n", f);
}

/* pop : pop and return top value from stack */
double pop(void)
{
    if (sp > 0)
        return val[--sp];
    else
    {
        printf("error: stack empty\n");
        return 0.0;
    }
}
