#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

typedef struct Node {
    char data;
    struct Node *next;
} Node;

// стек

typedef struct {
    Node *top;
} Stack;

void stack_init(Stack *s) {
    s->top = NULL;
}

int stack_is_empty(Stack *s) {
    return s->top == NULL;
}

int stack_is_full(Stack *s) {
    return 0;
}

void push(Stack *s, char x) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = x;
    n->next = s->top;
    s->top = n;
}

char pop(Stack *s) {
    if (stack_is_empty(s)) {
        printf("Помилка: стек порожній\n");
        return 0;
    }
    Node *n = s->top;
    char x = n->data;
    s->top = n->next;
    free(n);
    return x;
}

char peek(Stack *s) {
    if (stack_is_empty(s)) {
        printf("Помилка: стек порожній\n");
        return 0;
    }
    return s->top->data;
}

// черга

typedef struct {
    Node *head;
    Node *tail;
} Queue;

void queue_init(Queue *q) {
    q->head = NULL;
    q->tail = NULL;
}

int queue_is_empty(Queue *q) {
    return q->head == NULL;
}

int queue_is_full(Queue *q) {
    return 0;
}

void enqueue(Queue *q, char x) {
    Node *n = (Node *)malloc(sizeof(Node));
    n->data = x;
    n->next = NULL;
    if (q->tail == NULL) {
        q->head = n;
    } else {
        q->tail->next = n;
    }
    q->tail = n;
}

char dequeue(Queue *q) {
    if (queue_is_empty(q)) {
        printf("Помилка: черга порожня\n");
        return 0;
    }
    Node *n = q->head;
    char x = n->data;
    q->head = n->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(n);
    return x;
}

char peek_front(Queue *q) {
    if (queue_is_empty(q)) {
        printf("Помилка: черга порожня\n");
        return 0;
    }
    return q->head->data;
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
