#ifndef CALC_H
#define CALC_H

#define MAXOP 100  /* max size of operand or operator */
#define NUMBER '0' /* signal that a number was found */
#define MAXVAL 100 /* maximum depth of val stack */
#define BUFSIZE 100

/* main.c */
void push(double);
double pop(void);

/* getop.c */
int getop(char[]);

/* getch.c */
int getch(void);
void ungetch(int);

#endif
