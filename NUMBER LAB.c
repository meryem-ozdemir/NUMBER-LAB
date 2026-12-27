
#include <stdio.h>

/* ---------- Prototypes ---------- */
int is_prime(int n);
int gcd(int a, int b);
int lcm(int a, int b);
void prime_factors(int n);
void list_divisors(int n);

void show_menu(void);
int read_int(int *value);
int read_number(const char *prompt, int min_value, int *value);
void do_primality(void);
void do_gcd_lcm(void);
void do_factorization(void);
void do_divisors(void);

/* main: only shows the menu, reads the choice and calls the related function. */
int main(void)
{
    int choice = -1;
    int status;

    do
    {
        show_menu();
        status = read_int(&choice);

        if (status == -1)   /* end of input */
        {
            break;
        }
        if (status == 0)    /* not a number */
        {
            printf("Warning: invalid choice, please enter a number between 0 and 4.\n");
            choice = -1;
            continue;
        }

        switch (choice)
        {
            case 1: do_primality();     break;
            case 2: do_gcd_lcm();       break;
            case 3: do_factorization(); break;
            case 4: do_divisors();      break;
            case 0: printf("Exiting program...\n"); break;
            default:
                printf("Warning: invalid choice, please enter a number between 0 and 4.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

/* Prints the main menu. */
void show_menu(void)
{
    printf("\n===== NUMBER LAB =====\n");
    printf("1. Primality test\n");
    printf("2. GCD / LCM\n");
    printf("3. Prime factorization\n");
    printf("4. List divisors\n");
    printf("0. Exit\n");
    printf("Your choice: ");
}

/* Reads one integer and discards the rest of the line.
   Returns 1 on success, 0 if the input is not a number, -1 on end of input. */
int read_int(int *value)
{
    int c;
    int status = scanf("%d", value);

    if (status == EOF)
    {
        return -1;
    }
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
    return status;
}

/* Asks for a number until it is >= min_value.
   Returns 1 on success, 0 if the input ended. */
int read_number(const char *prompt, int min_value, int *value)
{
    int status;

    while (1)
    {
        printf("%s", prompt);
        status = read_int(value);

        if (status == -1)
        {
            return 0;
        }
        if (status == 1 && *value >= min_value)
        {
            return 1;
        }
        printf("Invalid number, please enter a positive number.\n");
    }
}

/* Task 1: reads a number and prints whether it is prime. */
void do_primality(void)
{
    int n;

    if (!read_number("Enter a number: ", 0, &n))
    {
        return;
    }
    if (is_prime(n))
    {
        printf("%d is a prime number.\n", n);
    }
    else
    {
        printf("%d is not a prime number.\n", n);
    }
}

/* Task 2: reads two positive numbers and prints their GCD and LCM. */
void do_gcd_lcm(void)
{
    int a, b;

    if (!read_number("Enter first number: ", 1, &a) ||
        !read_number("Enter second number: ", 1, &b))
    {
        return;
    }
    printf("GCD: %d\n", gcd(a, b));
    printf("LCM: %d\n", lcm(a, b));
}

/* Task 3: reads a number (at least 2) and prints its prime factorization. */

void do_factorization(void)
{
    int n;

    while (1)
    {
        if (!read_number("Enter a number (at least 2): ", 1, &n))
        {
            return;
        }
        if (n >= 2)
        {
            break;
        }
        printf("1 has no prime factors, please enter a number that is at least 2.\n");
    }
    printf("%d = ", n);
    prime_factors(n);
    printf("\n");
}
/* Task 4: reads a positive number and lists its divisors. */
void do_divisors(void)
{
    int n;

    if (!read_number("Enter a positive integer: ", 1, &n))
    {
        return;
    }
    list_divisors(n);
}

/* Returns 1 if n is prime, 0 otherwise (0 and 1 are not prime). */
int is_prime(int n)
{
    int i;

    if (n < 2)
    {
        return 0;
    }
    for (i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            return 0;
        }
    }
    return 1;
}

/* Recursive Euclidean algorithm: returns the GCD of a and b. */
int gcd(int a, int b)
{
    if (b == 0)
    {
        return a;
    }
    return gcd(b, a % b);
}

/* Returns the LCM of a and b using LCM = a / gcd * b (divide first to avoid overflow). */
int lcm(int a, int b)
{
    return (a / gcd(a, b)) * b;
}

/* Prints the prime factorization of n (n >= 2) in exponent notation, e.g. 2^3 * 3^2 * 5. */
void prime_factors(int n)
{
    int first = 1;
    int count;
    int i;

    for (i = 2; i * i <= n; i++)
    {
        count = 0;
        while (n % i == 0)
        {
            n = n / i;
            count++;
        }
        if (count > 0)
        {
            if (!first)
            {
                printf(" * ");
            }
            printf("%d", i);
            if (count > 1)
            {
                printf("^%d", count);
            }
            first = 0;
        }
    }
    if (n > 1)   /* what remains is a prime factor larger than sqrt */
    {
        if (!first)
        {
            printf(" * ");
        }
        printf("%d", n);
    }
}

/* Prints all divisors of n in increasing order, how many there are, and a message if n is prime. */
void list_divisors(int n)
{
    int count = 0;
    int i;

    printf("Divisors: ");
    for (i = 1; i <= n; i++)
    {
        if (n % i == 0)
        {
            printf("%d ", i);
            count++;
        }
    }
    printf("\nNumber of divisors: %d\n", count);

    if (count == 2)   /* a prime number has exactly two divisors */
    {
        printf("%d is a prime number.\n", n);
    }
}
