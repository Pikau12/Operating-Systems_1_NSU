#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 
#include <string.h>

 
int main(int argc, char *argv[]) {
    printf("PID - %d\n", getpid());
    sleep(1);
    execvp(argv[0], argv);
    printf("Hello world");
    return 0;
}