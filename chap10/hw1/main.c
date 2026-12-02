#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void push(struct node **top, int data);
int pop(struct node **top);
void print_stack(struct node *top);

int main()
{
    struct node *top = NULL;
    char buf[100];

    while (scanf("%s", buf) == 1) {
        char *endptr;
        long val = strtol(buf, &endptr, 10);

        if (*buf != '\0' && *endptr == '\0' && val > 0) {
            push(&top, (int)val);
        } else {
            printf("Print stack\n");
            print_stack(top);
            break;
        }
    }

    return 0;
}

void push(struct node **top, int data)
{
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        perror("malloc");
        exit(1);
    }
    new_node->data = data;
    new_node->next = *top;
    *top = new_node;
}

int pop(struct node **top)
{
    if (*top == NULL) {
        return -1;
    }
    struct node *temp = *top;
    int val = temp->data;
    *top = temp->next;
    free(temp);
    return val;
}

void print_stack(struct node *top)
{
    while (top != NULL) {
        printf("%d\n", top->data);
        top = top->next;
    }
}
