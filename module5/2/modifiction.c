#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int global_init = 42;              
 
int main() {
    int local_init = 123;
    printf("PID - %d\n", getpid());
    printf("global_init:  %d  %p\n", global_init, (void*)&global_init);
    printf("local_init:   %d  %p\n", local_init, (void*)&local_init);

    pid_t pid = fork();

    if (pid == 0) {
        // Дочерний процесс
        printf("\nДочерний процесс:\n");
        printf("PID child - %d\n", getpid());
        printf("PID parent - %d\n", getppid());

        printf("watch -n1 'ps -p %d,%d -o pid,ppid,stat,cmd'\n", getpid(), getppid());

        printf("global_init in child:  %d   %p\n", global_init, (void*)&global_init);
        printf("local_init in child :  %d   %p\n", local_init,  (void*)&local_init);

        global_init = 178;
        local_init = 456;

        printf("global_init in child:  %d  %p\n", global_init, (void*)&global_init);
        printf("local_init in child :  %d  %p\n", local_init,  (void*)&local_init);
        sleep(10);
        exit(5);
    
    } else if (pid < 0) {
        printf("Ошибка fork");
        exit(EXIT_FAILURE);
    } else {
        // Родительский процесс 
        printf("\nРодительский процесс (после fork), PID дочернего процесса = %d\n", pid);
        printf("global_init в родительском процессе: %d   %p\n", global_init, (void*)&global_init);
        printf("local_init в родительском процессе : %d   %p\n", local_init, (void*)&local_init);
        sleep(60);

       int status;
        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
        
        if (WIFEXITED(status)) {
            printf("Дочерний процесс завершился с кодом %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Дочерний процесс был завершён сигналом %d\n", WTERMSIG(status));
        } else if (WIFSTOPPED(status)) {
            printf("Дочерний процесс был остановлен сигналом %d\n", WSTOPSIG(status));
        } else {
            printf("Дочерний процесс завершился ненормально\n");
        } 
    
    }
    printf("\nРодительский процесс завершён\n");

    return 0;
}