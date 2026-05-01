#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 
#include <string.h>

int global_init = 42;              
int global_uninit;                
const int global_const = 100;     

void print_addresses() {
    int local_var = 1;           
    static int static_var = 2;   
    const int const_local = 3;    

    printf("Local variable:        %p\n", (void*)&local_var);
    printf("Static variable:       %p\n", (void*)&static_var);
    printf("Const local variable:  %p\n", (void*)&const_local);
}

 int* init_print_addresses(){
    int b = 123;
    return &b; 
} 
 
int main() {
    printf("PID - %d\n", getpid());
    printf("Global initialized:    %p\n", (void*)&global_init);
    printf("Global uninitialized:  %p\n", (void*)&global_uninit);
    printf("Global const:          %p\n", (void*)&global_const);
    print_addresses();
     int* ptr = init_print_addresses();
    printf("init_print_addresses: %p\n", (void*)ptr);  
    return 0;
}