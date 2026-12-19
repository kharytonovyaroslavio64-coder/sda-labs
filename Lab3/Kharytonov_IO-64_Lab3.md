<div align="center">

МІНІСТЕРСТВО ОСВІТИ І НАУКИ УКРАЇНИ<br>
НАЦІОНАЛЬНИЙ ТЕХНІЧНИЙ УНІВЕРСИТЕТ УКРАЇНИ<br>
«КИЇВСЬКИЙ ПОЛІТЕХНІЧНИЙ ІНСТИТУТ імені ІГОРЯ СІКОРСЬКОГО»<br>
Факультет інформатики та обчислювальної техніки<br>
Кафедра обчислювальної техніки

<br>

**ЗВІТ**<br>
з лабораторної роботи № 3<br>
з дисципліни «Структури даних та алгоритми»<br>
на тему «Стеки та черги»<br>
Варіант 25

</div>

<br>

Виконав: студент групи ІО-64 Харитонов Ярослав Володимирович<br>
Перевірив: Русінов Володимир Володимирович

<div align="center">Київ – 2026</div>

---

## 1. Завдання

Для розв’язання задачі написати дві програми, що реалізують ту саму структуру даних двома способами: на основі масиву фіксованого розміру (черга – кільцева) та на основі однозв’язного списку. Прикладна логіка в обох програмах однакова, відрізняється лише реалізація стека і черги.

**Варіант 25:** одночасно використовуючи стек і чергу, перевірити, чи є вхідне слово паліндромом: символи слова одночасно додаються в стек і в чергу; далі елементи виймаються по одному з обох структур і порівнюються. Вивести «так»/«ні».

## 2. Текст програм

Програма 1 (масив) – [lab3_array.c](lab3_array.c)

```c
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
```

Програма 2 (однозв’язний список) – [lab3_list.c](lab3_list.c)

```c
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
```

## 3. Скріншоти тестування

Під час кожного запуску програма також виконує pop і dequeue з порожніх структур та додає 51 елемент (MAX_SIZE + 1) у стек і чергу.

Програма 1 (масив):

![array racecar](images/array_racecar.png)

![array hello](images/array_hello.png)

Програма 2 (список):

![list racecar](images/list_racecar.png)

![list hello](images/list_hello.png)

## 4. Висновки

Обидві програми правильно визначають паліндром, на порожній структурі виводять повідомлення, але масивна реалізація обмежена 50 елементами, а списочна – ні.
