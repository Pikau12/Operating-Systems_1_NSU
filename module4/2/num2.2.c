#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <signal.h>
#include <string.h>

#define HEAP_ALLOC_SIZE  (1 << 20) 

int main() {
    printf("PID - %d\n", getpid());
    sleep(20);
    
    void *heap_ptrs[100];
    for (int i = 0; i < 10; i++) {
        heap_ptrs[i] = malloc(HEAP_ALLOC_SIZE);
        if (!heap_ptrs[i]) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }
        printf("Выделено %d MiB на куче, адрес: %p\n", (i + 1), heap_ptrs[i]);
        sleep(1); 
    }

    for (int i = 0; i < 10; i++) {
        free(heap_ptrs[i]);
        printf("Освобождено %d MiB\n", (i + 1));
        sleep(1);
    }

    printf("\nПрограмма завершена\n");

    return 0;
}