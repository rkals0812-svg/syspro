#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    printf("parental process start\n");
    
    if (fork() == 0) {
        execl("/bin/echo", "echo", "hello", NULL);
        fprintf(stderr, "First fail\n");
        exit(1);
    }
    
    printf("prarental process end\n");
    
    return 0;
}
