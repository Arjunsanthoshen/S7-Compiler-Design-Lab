#include <stdio.h>
#include <time.h>

void fun1() {
    for (int i = 0; i < 5; i++)
        printf("Hello\n");
}

void fun2() {
    printf("Hello\n");
    printf("Hello\n");
    printf("Hello\n");
    printf("Hello\n");
    printf("Hello\n");
}

void main() {
    clock_t t;

    t = clock();
    fun1();
    t = clock() - t;

    printf("/normal loop/\n");
    printf("Time taken: %f seconds\n\n", (double)t / CLOCKS_PER_SEC);

    t = clock();
    fun2();
    t = clock() - t;

    printf("/unrolled loop/\n");
    printf("Time taken: %f seconds\n", (double)t / CLOCKS_PER_SEC);
}