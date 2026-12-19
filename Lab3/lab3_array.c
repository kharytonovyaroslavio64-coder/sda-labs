#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

// стек

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void stack_init(Stack *s) {
    s->top = -1;
}

int stack_is_empty(Stack *s) {
    return s->top == -1;
}

int stack_is_full(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack *s, char x) {
    if (stack_is_full(s)) {
        printf("Помилка: стек заповнений\n");
        return;
    }
    s->top++;
    s->data[s->top] = x;
}

char pop(Stack *s) {
    if (stack_is_empty(s)) {
        printf("Помилка: стек порожній\n");
        return 0;
    }
    char x = s->data[s->top];
    s->top--;
    return x;
}

char peek(Stack *s) {
    if (stack_is_empty(s)) {
        printf("Помилка: стек порожній\n");
        return 0;
    }
    return s->data[s->top];
}

// черга

typedef struct {
    char data[MAX_SIZE];
    int head;
    int tail;
    int count;
} Queue;

void queue_init(Queue *q) {
    q->head = 0;
    q->tail = 0;
    q->count = 0;
}

int queue_is_empty(Queue *q) {
    return q->count == 0;
}

int queue_is_full(Queue *q) {
    return q->count == MAX_SIZE;
}

void enqueue(Queue *q, char x) {
    if (queue_is_full(q)) {
        printf("Помилка: черга заповнена\n");
        return;
    }
    q->data[q->tail] = x;
    q->tail = (q->tail + 1) % MAX_SIZE;
    q->count++;
}

char dequeue(Queue *q) {
    if (queue_is_empty(q)) {
        printf("Помилка: черга порожня\n");
        return 0;
    }
    char x = q->data[q->head];
    q->head = (q->head + 1) % MAX_SIZE;
    q->count--;
    return x;
}

char peek_front(Queue *q) {
    if (queue_is_empty(q)) {
        printf("Помилка: черга порожня\n");
        return 0;
    }
    return q->data[q->head];
}

// задача

int main() {
    system("chcp 65001 > nul");

    Stack s;
    Queue q;
    char word[100];
    int i;

    stack_init(&s);
    queue_init(&q);

    printf("Введіть слово: ");
    scanf("%s", word);

    for (i = 0; i < strlen(word); i++) {
        if (stack_is_full(&s) || queue_is_full(&q)) {
            printf("Слово занадто довге\n");
            break;
        }
        push(&s, word[i]);
        enqueue(&q, word[i]);
    }

    int palindrome = 1;
    while (!stack_is_empty(&s)) {
        char a = pop(&s);
        char b = dequeue(&q);
        if (a != b) {
            palindrome = 0;
        }
    }

    if (palindrome) {
        printf("Паліндром: так\n");
    } else {
        printf("Паліндром: ні\n");
    }

    printf("\nPop з порожнього стека:\n");
    pop(&s);
    printf("Dequeue з порожньої черги:\n");
    dequeue(&q);

    printf("\nДодаємо %d елементів у стек і чергу:\n", MAX_SIZE + 1);
    for (i = 0; i < MAX_SIZE + 1; i++) {
        push(&s, 'a');
        enqueue(&q, 'a');
    }

    while (!stack_is_empty(&s)) {
        pop(&s);
    }
    while (!queue_is_empty(&q)) {
        dequeue(&q);
    }

    printf("\nКінець програми\n");
    return 0;
}
