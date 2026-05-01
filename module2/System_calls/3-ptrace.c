#include <stdio.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/user.h>  // Для структуры user_regs_struct

int main() {
    pid_t child = fork();

    if (child == 0) {
        // Дочерний процесс
        ptrace(PTRACE_TRACEME, 0, NULL, NULL);
        execlp("/home/denis/Labs/Operating-Systems/module2/System_calls/1.a.2-writer", "1.a.2-writer", NULL);
    } else {
        // Родительский процесс 
        int status;
        struct user_regs_struct regs;  // Регистры процесса

        waitpid(child, &status, 0);  
        while (1) {
            // Ожидаем, когда дочерний процесс вызовет системный вызов
            ptrace(PTRACE_SYSCALL, child, NULL, NULL);
            waitpid(child, &status, 0);  // Ожидаем события от процесса

            if (WIFEXITED(status)) break;  // Если процесс завершился, выходим

            // Получаем регистры процесса
            ptrace(PTRACE_GETREGS, child, NULL, &regs);
            printf("Системный вызов: %lld\n", regs.orig_rax); 

            ptrace(PTRACE_SYSCALL, child, NULL, NULL);
            waitpid(child, &status, 0);  
        }
    }

    return 0;
}