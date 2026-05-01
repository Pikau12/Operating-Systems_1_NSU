#include <unistd.h>

int main() {
    const char msg[] = "Hello, world!\n";
    
    asm volatile (
        "mov $1, %%rax\n"     // SYS_write (1)
        "mov $1, %%rdi\n"     // STDOUT_FILENO (1)
        "mov %0, %%rsi\n"     // Адрес сообщения
        "mov $14, %%rdx\n"    // Длина строки
        "syscall\n"           // Вызов системного вызова
        :
        : "r" (msg)
        : "rax", "rdi", "rsi", "rdx"
    );

    asm volatile (
        "mov $60, %%rax\n"    // SYS_exit (60)
        "mov $0, %%rdi\n"     // Код возврата 0
        "syscall\n"
        :
        :
        : "rax", "rdi"
    );

    return 0;
}