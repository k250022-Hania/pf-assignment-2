#include <stdio.h>

#define MAX 5  

void push(int stack[], int *top) {
    int value;

    if (*top == MAX - 1) {
        printf("Stack is full! Cannot add more elements.\n");
        return;
    }

    printf("Enter a number to push onto the stack: ");
    scanf("%d", &value);

    (*top)++;
    stack[*top] = value;

    printf("%d has been successfully pushed.\n", value);
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack is empty! Nothing to remove.\n");
        return;
    }

    printf("%d has been removed (popped) from the stack.\n", stack[*top]);
    (*top)--;
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("No elements in the stack.\n");
        return;
    }

    printf("Element at the top: %d\n", stack[top]);
}

void display(int stack[], int top) {
    int i;
    if (top == -1) {
        printf("Stack currently has no data.\n");
        return;
    }

    printf("Stack contents (from top to bottom):\n");
    for (i = top; i >= 0; i--) {
        printf("%d\n", stack[i]);
    }
}

int main() {
    int stack[MAX];
    int top = -1;
    int choice;

    printf("===== Stack Operations Using Array =====\n");

    do {
        printf("\n----------- MAIN MENU -----------\n");
        printf("1. Push Element\n");
        printf("2. Pop Element\n");
        printf("3. Peek Top Element\n");
        printf("4. Display Stack\n");
        printf("0. Exit Program\n");
        printf("---------------------------------\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push(stack, &top);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 0:
                printf("Closing program... Have a nice day!\n");
                break;
            default:
                printf("Invalid input! Please enter a valid option.\n");
        }

    } while (choice != 0);

    return 0;
}

