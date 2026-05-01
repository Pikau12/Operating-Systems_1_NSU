    #include <stdio.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <sys/mman.h>
    #include <signal.h>
    #include <string.h>

    #define MMAP_SIZE        (10 * sysconf(_SC_PAGESIZE)) 

    static void *mmap_region = NULL;

    void segfault_handler(int sig) {
        printf("Пойман SIGSEGV (нарушение прав доступа к памяти)!\n");
        exit(EXIT_FAILURE);
    }
    
    int main() {
        printf("PID - %d\n", getpid());
        sleep(20);

        mmap_region = mmap(NULL, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (mmap_region == MAP_FAILED) {
            perror("mmap failed");
            exit(EXIT_FAILURE);
        }
        printf("Mmap-регион создан: %p - %p\n", mmap_region, (char*)mmap_region + MMAP_SIZE);
        sleep(10);  

        printf("\nИзменение прав доступа\n");

        if (mprotect(mmap_region, MMAP_SIZE, PROT_WRITE) == -1) {
            perror("mprotect(PROT_WRITE) failed");
        } else {
            printf("Права изменены: только запись\n");
        
            signal(SIGSEGV, segfault_handler);
            printf("Попытка чтения\n");
            char tmp = *((char*)mmap_region);  
            (void)tmp;
        }
        sleep(20);

// по


/*          if (mprotect(mmap_region, MMAP_SIZE, PROT_READ) == -1) {
            perror("mprotect(PROT_READ) failed");
        } else {
            printf("Права изменены: только чтение\n");
            printf("Попытка записи\n");
            *((char*)mmap_region) = 'X'; 
        } */

        printf("\nОтсоединение страниц\n");
        size_t page_size = sysconf(_SC_PAGESIZE);
        void *region_to_unmap = (char*)mmap_region + 3 * page_size;
        if (munmap(region_to_unmap, 3 * page_size) == -1) {
            perror("munmap failed");
        } else {
            printf("Страницы 4-6 отсоединены\n");
        }
        sleep(10);  

        munmap(mmap_region, MMAP_SIZE);
        printf("\nПрограмма завершена\n");

        return 0;
    }