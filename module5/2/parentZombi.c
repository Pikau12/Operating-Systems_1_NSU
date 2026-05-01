#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();
    if (pid == 0) {
        pid_t pid2 = fork();
        if (pid2 == 0) {
            printf("Внук PID: %d, Родитель PID: %d\n", getpid(),  getppid());
            sleep(30); 
            printf("Внук PID: %d, Родитель PID: %d\n", getpid(),  getppid());
            sleep(30); 
        } else if (pid2 > 0) {
            printf("Отец PID: %d, Родитель PID: %d\n", getpid(),  getppid());
            sleep(20); 
            exit(0);

        }
      
    } else if (pid > 0) {
        printf("Дед PID: %d, Родитель PID: %d\n", getpid(),  getppid());
        sleep(60); 
        
        exit(0);
    } else {
        perror("fork");
        exit(1);
    }
}