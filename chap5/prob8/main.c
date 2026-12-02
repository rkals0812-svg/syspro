#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
    int fd;
    char savedText[10][100] = {0};
    char buf;
    int row = 0, col = 0, total = 0;
    char input[100];

    if (argc < 2) {
        fprintf(stderr, "How to use : %s file\n", argv[0]);
        exit(1);
    }
    if ((fd = open(argv[1], O_RDONLY)) == -1) {
        perror(argv[1]);
        exit(2);
    }

    while (read(fd, &buf, 1) > 0) {
        if (buf == '\n') {
            savedText[row][col] = '\0';
            row++;
            col = 0;
        } else {
            savedText[row][col++] = buf;
        }
    }
    if (col > 0) {
        savedText[row][col] = '\0';
        row++;
    }
    total = row;
    close(fd);

    printf("File read success\n");
    printf("Total Line : %d\n", total);
    printf("You can choose 1 ~ %d Line\n", total);
    printf("Pls 'Enter' the line to select : ");
    scanf("%s", input);

    if (strcmp(input, "*") == 0) {
        for (int i = 0; i < total; i++)
            printf("%s\n", savedText[i]);
    } else if (strchr(input, '-') != NULL) {
        int start, end;
        sscanf(input, "%d-%d", &start, &end);
        for (int i = start - 1; i < end && i < total; i++)
            if (i >= 0) printf("%s\n", savedText[i]);
    } else if (strchr(input, ',') != NULL) {
        char *token = strtok(input, ",");
        while (token != NULL) {
            int line = atoi(token);
            if (line >= 1 && line <= total)
                printf("%s\n", savedText[line - 1]);
            token = strtok(NULL, ",");
        }
    } else {
        int line = atoi(input);
        if (line >= 1 && line <= total)
            printf("%s\n", savedText[line - 1]);
    }

    exit(0);
}
