#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <locale.h>

// Структура элемента списка
typedef struct Node {
    int data;
    int priority; // Приоритет для приоритетной очереди
    struct Node* next;
} Node;

// Структура приоритетной очереди
typedef struct {
    Node* front;
} PriorityQueue;

// Структура обычной очереди
typedef struct {
    Node* front;
    Node* rear;
} Queue;

// Структура стека (теперь с двумя указателями)
typedef struct {
    Node* top;      // Вершина стека (последний добавленный)
    Node* bottom;   // Дно стека (первый добавленный)
} Stack;

// Функции для приоритетной очереди
PriorityQueue* createPriorityQueue() {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->front = NULL;
    return pq;
}

void enqueuePriority(PriorityQueue* pq, int data, int priority) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->priority = priority;
    newNode->next = NULL;

    if (pq->front == NULL || priority > pq->front->priority) {
        newNode->next = pq->front;
        pq->front = newNode;
    }
    else {
        Node* current = pq->front;
        while (current->next != NULL && current->next->priority >= priority) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    printf("Добавлен элемент: %d с приоритетом: %d\n", data, priority);
}

int dequeuePriority(PriorityQueue* pq) {
    if (pq->front == NULL) {
        printf("Приоритетная очередь пуста!\n");
        return -1;
    }

    Node* temp = pq->front;
    int data = temp->data;
    int priority = temp->priority;
    pq->front = pq->front->next;
    free(temp);
    printf("Извлечен элемент: %d с приоритетом: %d\n", data, priority);
    return data;
}

bool isPriorityQueueEmpty(PriorityQueue* pq) {
    return pq->front == NULL;
}

void printPriorityQueue(PriorityQueue* pq) {
    if (pq->front == NULL) {
        printf("Приоритетная очередь пуста!\n");
        return;
    }

    Node* current = pq->front;
    printf("Приоритетная очередь: ");
    while (current != NULL) {
        printf("(%d, приоритет: %d) ", current->data, current->priority);
        current = current->next;
    }
    printf("\n");
}

// Функции для обычной очереди
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue* q, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    }
    else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    printf("Добавлен элемент: %d\n", data);
}

int dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Очередь пуста!\n");
        return -1;
    }

    Node* temp = q->front;
    int data = temp->data;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    printf("Извлечен элемент: %d\n", data);
    return data;
}

bool isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void printQueue(Queue* q) {
    if (q->front == NULL) {
        printf("Очередь пуста!\n");
        return;
    }

    Node* current = q->front;
    printf("Очередь: ");
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Функции для стека (модифицированные)
Stack* createStack() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->top = NULL;
    s->bottom = NULL;
    return s;
}

void push(Stack* s, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (s->top == NULL) {
        // Первый элемент
        s->top = s->bottom = newNode;
    }
    else {
        // Добавляем в конец (как в очереди)
        s->bottom->next = newNode;
        s->bottom = newNode;
    }
    printf("Добавлен элемент: %d\n", data);
}

int pop(Stack* s) {
    if (s->top == NULL) {
        printf("Стек пуст!\n");
        return -1;
    }

    // Находим предпоследний элемент
    Node* current = s->top;
    Node* prev = NULL;

    while (current->next != NULL) {
        prev = current;
        current = current->next;
    }

    int data = current->data;

    if (prev == NULL) {
        // Удаляем единственный элемент
        free(s->top);
        s->top = s->bottom = NULL;
    }
    else {
        // Удаляем последний элемент
        prev->next = NULL;
        s->top = prev;
        free(current);
    }

    printf("Извлечен элемент: %d\n", data);
    return data;
}

bool isStackEmpty(Stack* s) {
    return s->top == NULL;
}

void printStack(Stack* s) {
    if (s->top == NULL) {
        printf("Стек пуст!\n");
        return;
    }

    Node* current = s->top;
    printf("Стек: ");
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Функции для освобождения памяти
void freePriorityQueue(PriorityQueue* pq) {
    while (!isPriorityQueueEmpty(pq)) {
        dequeuePriority(pq);
    }
    free(pq);
}

void freeQueue(Queue* q) {
    while (!isQueueEmpty(q)) {
        dequeue(q);
    }
    free(q);
}

void freeStack(Stack* s) {
    while (!isStackEmpty(s)) {
        pop(s);
    }
    free(s);
}

// Меню для работы с приоритетной очередью
void priorityQueueMenu() {
    PriorityQueue* pq = createPriorityQueue();
    int choice, data, priority;

    do {
        printf("\n=== МЕНЮ ПРИОРИТЕТНОЙ ОЧЕРЕДИ ===\n");
        printf("1. Добавить элемент\n");
        printf("2. Извлечь элемент\n");
        printf("3. Показать очередь\n");
        printf("4. Проверить на пустоту\n");
        printf("0. Вернуться в главное меню\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Введите данные: ");
            scanf("%d", &data);
            printf("Введите приоритет: ");
            scanf("%d", &priority);
            enqueuePriority(pq, data, priority);
            break;
        case 2:
            dequeuePriority(pq);
            break;
        case 3:
            printPriorityQueue(pq);
            break;
        case 4:
            if (isPriorityQueueEmpty(pq)) {
                printf("Очередь пуста\n");
            }
            else {
                printf("Очередь не пуста\n");
            }
            break;
        case 0:
            freePriorityQueue(pq);
            printf("Возврат в главное меню...\n");
            break;
        default:
            printf("Неверный выбор!\n");
        }
    } while (choice != 0);
}

// Меню для работы с обычной очередью
void queueMenu() {
    Queue* q = createQueue();
    int choice, data;

    do {
        printf("\n=== МЕНЮ ОЧЕРЕДИ ===\n");
        printf("1. Добавить элемент\n");
        printf("2. Извлечь элемент\n");
        printf("3. Показать очередь\n");
        printf("4. Проверить на пустоту\n");
        printf("0. Вернуться в главное меню\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Введите данные: ");
            scanf("%d", &data);
            enqueue(q, data);
            break;
        case 2:
            dequeue(q);
            break;
        case 3:
            printQueue(q);
            break;
        case 4:
            if (isQueueEmpty(q)) {
                printf("Очередь пуста\n");
            }
            else {
                printf("Очередь не пуста\n");
            }
            break;
        case 0:
            freeQueue(q);
            printf("Возврат в главное меню...\n");
            break;
        default:
            printf("Неверный выбор!\n");
        }
    } while (choice != 0);
}

// Меню для работы со стеком
void stackMenu() {
    Stack* s = createStack();
    int choice, data;

    do {
        printf("\n=== МЕНЮ СТЕКА ===\n");
        printf("1. Добавить элемент (push)\n");
        printf("2. Извлечь элемент (pop)\n");
        printf("3. Показать стек\n");
        printf("4. Проверить на пустоту\n");
        printf("0. Вернуться в главное меню\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Введите данные: ");
            scanf("%d", &data);
            push(s, data);
            break;
        case 2:
            pop(s);
            break;
        case 3:
            printStack(s);
            break;
        case 4:
            if (isStackEmpty(s)) {
                printf("Стек пуст\n");
            }
            else {
                printf("Стек не пуст\n");
            }
            break;
        case 0:
            freeStack(s);
            printf("Возврат в главное меню...\n");
            break;
        default:
            printf("Неверный выбор!\n");
        }
    } while (choice != 0);
}

// Главное меню
int main() {
    setlocale(LC_ALL, "");
    int choice;

    do {
        printf("\n=== ГЛАВНОЕ МЕНЮ ===\n");
        printf("1. Работа с приоритетной очередью\n");
        printf("2. Работа с обычной очередью\n");
        printf("3. Работа со стеком\n");
        printf("0. Выход\n");
        printf("Выберите тип структуры: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            priorityQueueMenu();
            break;
        case 2:
            queueMenu();
            break;
        case 3:
            stackMenu();
            break;
        case 0:
            printf("Выход из программы...\n");
            break;
        default:
            printf("Неверный выбор!\n");
        }
    } while (choice != 0);

    return 0;
}