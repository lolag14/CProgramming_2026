#include <stdio.h>

#define LOWER 0   // lower limit of temperature table in Fahrenheit
#define UPPER 300 // upper limit
#define STEP 20   // step size

/* Print a Fahrenheit-Celsius table in reverse order, from 300 down to 0. */
int main()
{
    int fahr;

    printf("Fahrenheit\tCelsius\n");
    for (fahr = UPPER; fahr >= LOWER; fahr = fahr - STEP)
    {
        printf("%d\t%d\n", fahr, 5 * (fahr - 32) / 9);
    }
    return 0;
}
