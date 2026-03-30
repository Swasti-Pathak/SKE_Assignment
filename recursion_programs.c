#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long ull;

// factorial using recursion
ull factorial(unsigned int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// fibonacci using recursion
ull fibonacci(unsigned int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// sum of digits using recursion
unsigned int sum_of_digits(unsigned int n) {
    if (n < 10) return n;
    return n % 10 + sum_of_digits(n / 10);
}

// power using recursion
long long power(long long base, unsigned int exponent) {
    long long half;
    if (exponent == 0) return 1;
    if (exponent == 1) return base;
    half = power(base, exponent / 2);
    if (exponent % 2 == 0) return half * half;
    return base * half * half;
}

// gcd using recursion
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int main(void) {
    int choice = -1;
    while (choice != 0) {
        printf("\n1.Factorial 2.Fibonacci 3.SumDigits 4.Power 5.GCD 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) {
            unsigned int n;
            printf("n: ");
            scanf("%u", &n);
            printf("Factorial(%u) = %llu\n", n, factorial(n));
        } else if (choice == 2) {
            unsigned int n;
            printf("n: ");
            scanf("%u", &n);
            printf("Fibonacci(%u) = %llu\n", n, fibonacci(n));
        } else if (choice == 3) {
            long long n;
            printf("n: ");
            scanf("%lld", &n);
            printf("Sum of digits = %u\n", sum_of_digits((unsigned int)llabs(n)));
        } else if (choice == 4) {
            long long base;
            unsigned int exponent;
            printf("base exponent: ");
            scanf("%lld%u", &base, &exponent);
            printf("%lld^%u = %lld\n", base, exponent, power(base, exponent));
        } else if (choice == 5) {
            int a;
            int b;
            printf("a b: ");
            scanf("%d%d", &a, &b);
            a = abs(a);
            b = abs(b);
            printf("GCD = %d\n", gcd(a, b));
        }
    }
    return 0;
}

/*
Sample Output:

1.Factorial 2.Fibonacci 3.SumDigits 4.Power 5.GCD 0.Exit
Choose: 1
n: 5
Factorial(5) = 120

1.Factorial 2.Fibonacci 3.SumDigits 4.Power 5.GCD 0.Exit
Choose: 2
n: 10
Fibonacci(10) = 55

1.Factorial 2.Fibonacci 3.SumDigits 4.Power 5.GCD 0.Exit
Choose: 3
n: 9876
Sum of digits = 30

1.Factorial 2.Fibonacci 3.SumDigits 4.Power 5.GCD 0.Exit
Choose: 4
base exponent: 2 8
2^8 = 256

1.Factorial 2.Fibonacci 3.SumDigits 4.Power 5.GCD 0.Exit
Choose: 5
a b: 48 18
GCD = 6
*/
