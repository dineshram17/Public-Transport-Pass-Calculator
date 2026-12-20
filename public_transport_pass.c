#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>

#define N 100

typedef struct {
    const char *name;
    double rate;
} Category;

typedef struct {
    const char *name;
    double factor;
} Travel;

const Category cats[] = {
    {"Adult", 600},
    {"Student", 400},
    {"Senior Citizen", 350}
};

const Travel trips[] = {
    {"Local Route", 1.0},
    {"Express Route", 1.5}
};

int choice(const char *prompt, int lo, int hi)
{
    char b[N], *e;
    long v;

    for (;;) {
        printf("%s", prompt);

        if (!fgets(b, sizeof b, stdin))
            return -1;

        errno = 0;
        v = strtol(b, &e, 10);

        while (isspace((unsigned char)*e))
            e++;

        if (e == b || *e || errno == ERANGE ||
            v < lo || v > hi)
            puts("Invalid input. Please enter a listed number.");
        else
            return (int)v;
    }
}

int main(void)
{
    int c, t;
    double amount;

    puts("PUBLIC TRANSPORT PASS CALCULATOR");

    puts("Categories: 1 Adult Rs.600, 2 Student Rs.400, 3 Senior Rs.350");

    c = choice("Select category: ", 1, 3);

    if (c < 0)
        return 0;

    puts("Travel: 1 Local 1.00x, 2 Express 1.50x");

    t = choice("Select travel type: ", 1, 2);

    if (t < 0)
        return 0;

    amount = cats[c - 1].rate * trips[t - 1].factor;

    printf("Category: %s\nTravel: %s\nBase: Rs. %.2f\n"
           "Factor: %.2fx\nMonthly charge: Rs. %.2f\n",
           cats[c - 1].name, trips[t - 1].name,
           cats[c - 1].rate, trips[t - 1].factor, amount);

    puts("Illustrative sample fare only; "
         "confirm official rates with the operator.");

    return 0;
}
