#include <stdio.h>

void push(int stack[], int *top, int maxSize)
{
    if (*top == maxSize - 1)
    {
        printf("Stack Overflow");
    }
    else
    {
        int element;
        printf("Enter Element to push: ");
        scanf("%d", &element);
        (*top)++;
        stack[*top] = element;
        printf("Pushed %d successfully\n", element);
    }
}

void pop(int stack[], int *top)
{
    if (*top == -1)
    {
        printf("Stack is Underflow\n");
    }
    else
    {
        printf("Popped Element: %d\n", stack[*top]);
        (*top)--;
    }
}

void peek(int stack[], int top)
{

    if (top == -1)
    {
        printf("Stack is empty\n");
    }
    else
    {
        printf("Top element: %d\n", stack[top]);
    }
}

void display(int stack[], int top)
{

    if (top == -1)
    {
        printf("Stack is empty\n");
    }
    else
    {
        printf("Stack elements: ");
        for (int i = top; i >= 0; i--)
        {
            printf("%d ", stack[i]);
        }
        printf("\n");
    }
}

int main()
{
    int stack[100];
    int top = -1;
    int maxSize = 100;
    int operation;

    // function

    while (1)
    {
        printf("Enter which Operation you want to perform\n")
        printf("\n1. PUSH\n2. POP\n3. PEEK\n4. DISPLAY\n5. EXIT\n");
        scanf("%d", &operation);

        switch (operation)
        {
        case 1:
            push(stack, &top, maxSize);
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
        case 5:
            printf("Good Bye!");
            break;

        default:
        printf("Invalid Operation");
            break;
        }
    }
    return 0;
}