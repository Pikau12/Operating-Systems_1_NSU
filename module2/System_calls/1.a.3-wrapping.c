#include <unistd.h>
#include <sys/syscall.h>

static ssize_t myWrite(int fd, const void * buf, size_t count) {
    return syscall(SYS_write, fd, buf, count);
}

int main() {
    myWrite(1, "123\n", 4);
}