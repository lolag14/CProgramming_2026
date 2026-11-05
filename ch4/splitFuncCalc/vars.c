/**
 * vars.c - definitions (and initialization) of the stack variables.
 * main.c refers to them via extern, so the representation of the
 * stack stays hidden from the rest of the program.
 **/
#include "calc.h"

int sp = 0;         /* next free stack position */
double val[MAXVAL]; /* value stack */
