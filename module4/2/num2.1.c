#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <signal.h>
#include <string.h>

#define STACK_ARRAY_SIZE 40960 

void rec(int i) {
    char buf[STACK_ARRAY_SIZE];
    printf("Память вделена %d раз\n", i);
    i++;
    rec(i);
}
 
int main() {
    printf("PID - %d\n", getpid());
    sleep(20);
    int i = 1;
    rec(i);
    
    printf("\nПрограмма завершена\n");

    return 0;
}