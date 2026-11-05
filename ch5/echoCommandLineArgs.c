// Prints the command-line arguments on one line.
// argc counts the arguments (including the program name), argv points to the argument strings.
// Example: echo hello, world -> argc = 3, argv = { "echo", "hello,", "world" }
#include <stdio.h>

int main(int argc, char *argv[])
{
    int i;

    for (i = 1; i < argc; i++)
        printf("%s%s", argv[i], (i < argc - 1) ? " " : "");
    printf("\n");
    return 0;
}
