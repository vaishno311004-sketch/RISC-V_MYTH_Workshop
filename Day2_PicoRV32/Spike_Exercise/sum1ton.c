#include <stdio.h>

/* Additional Day 2 lab: native execution, RISC-V disassembly and Spike. */
int sum1ton(int n)
{
    int total = 0;
    for (int i = 1; i <= n; ++i)
        total += i;
    return total;
}

int main(void)
{
    const int n = 100;
    printf("Sum of numbers from 1 to %d is %d\n", n, sum1ton(n));
    return 0;
}
