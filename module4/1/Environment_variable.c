#include <stdio.h>
#include <stdlib.h>

int main() {
    const char* env = getenv("OK");
    printf("1. Initial value: %s\n", env);

    setenv("OK", "new_value", 1);

    env = getenv("OK");
    printf("2. Changed value: %s\n", env);

    return 0;
}