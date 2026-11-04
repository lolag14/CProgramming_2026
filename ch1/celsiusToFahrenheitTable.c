#include <stdio.h>

/* Print a Celsius-Fahrenheit table for celsius = 0, 20, ..., 300. */
int main()
{
    int fahr, celsius;
    int lower, upper, step;

    lower = 0;   // lower limit of temperature table in Celsius
    upper = 300; // upper limit
    step = 20;   // step size

    printf("Celsius\tFahrenheit\n");
    celsius = upper;
    while (celsius >= lower)
    {
        fahr = (9 * celsius) / 5 + 32;
        printf("%d\t%d\n", celsius, fahr);
        celsius = celsius - step;
    }
}
