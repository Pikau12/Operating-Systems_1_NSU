#include <stdio.h>

 int* init_print_addresses(){
    int b = 123;
    return &b; 
} 
 
int main() {

     int* ptr = init_print_addresses();
    printf("init_print_addresses: %p\n", (void*)ptr);  
    return 0;
}