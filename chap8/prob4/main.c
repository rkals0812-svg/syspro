#include <stdio.h>
#include <stdlib.h>

static void first_exit_handler(void);
static void second_exit_handler(void);

int main(void)
{
    if (atexit(first_exit_handler) != 0) {
        perror("first_exit_handler 등록할 수 없음");
        exit(1);
    }

    if (atexit(second_exit_handler) != 0) {
        perror("second_exit_handler 등록할 수 없음");
        exit(1);
    }

    printf("main done\n");
    exit(0);
}

static void first_exit_handler(void)
{
    printf("first exit handler\n");
}

static void second_exit_handler(void)
{
    printf("second exit handler\n");
}
