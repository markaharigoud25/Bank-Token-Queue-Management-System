#include <stdio.h>
#include <string.h>

#define MAX_QUEUE 5
#define NAME_LEN 30
#define WAIT_PER_CUSTOMER 5

struct Customer {
    int token;
    char name[NAME_LEN];
    char service[25];
};

struct Customer queue[MAX_QUEUE];
int front = 0;
int rear = -1;
int count = 0;
int nextToken = 101;
int issued = 0;
int served = 0;

char services[4][25] = {
    "Cash Deposit", "Cash Withdrawal", "Loan Enquiry", "Account Opening"
};

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard invalid input */
    }
}

int isEmpty(void) {
    return count == 0;
}

int isFull(void) {
    return count == MAX_QUEUE;
}

int enqueue(struct Customer c) {
    if (isFull()) return 0;
    rear = (rear + 1) % MAX_QUEUE;
    queue[rear] = c;
    count++;
    return 1;
}

int dequeue(struct Customer *c) {
    if (isEmpty()) return 0;
    *c = queue[front];
    front = (front + 1) % MAX_QUEUE;
    count--;
    return 1;
}

int peek(struct Customer *c) {
    if (isEmpty()) return 0;
    *c = queue[front];
    return 1;
}

void issueToken(void) {
    struct Customer c;
    int choice;

    if (isFull()) {
        printf("\nSorry, the waiting hall is full (%d customers).\n", MAX_QUEUE);
        printf("Token cannot be issued now. Please try again later.\n");
        return;
    }

    printf("Enter customer name: ");
    if (scanf(" %29[^\n]", c.name) != 1) {
        clearInput();
        printf("Invalid name. Token not issued.\n");
        return;
    }

    printf(" 1. Cash Deposit\n 2. Cash Withdrawal\n");
    printf(" 3. Loan Enquiry\n 4. Account Opening\n");
    printf("Select service (1-4): ");
    if (scanf("%d", &choice) != 1) {
        clearInput();
        printf("Invalid service. Token not issued.\n");
        return;
    }

    if (choice < 1 || choice > 4) {
        printf("\nInvalid service. Token not issued.\n");
        return;
    }

    c.token = nextToken;
    strcpy(c.service, services[choice - 1]);
    if (!enqueue(c)) {
        printf("Queue is full. Token not issued.\n");
        return;
    }
    nextToken++;
    issued++;

    printf("\nToken issued successfully!\n");
    printf("Token number   : %d\n", c.token);
    printf("Customer       : %s\n", c.name);
    printf("Service        : %s\n", c.service);
    printf("Customers ahead: %d\n", count - 1);
    printf("Estimated wait : %d minutes\n", (count - 1) * WAIT_PER_CUSTOMER);
}

void callNext(void) {
    struct Customer c;
    if (!dequeue(&c)) {
        printf("\nNo customers are waiting.\n");
        return;
    }
    served++;
    printf("\n>>> Now serving token %d <<<\n", c.token);
    printf("Customer : %s\n", c.name);
    printf("Service  : %s\n", c.service);
    printf("Customers still waiting: %d\n", count);
}

void showNext(void) {
    struct Customer c;
    if (!peek(&c)) {
        printf("\nNo customers are waiting.\n");
        return;
    }
    printf("\nNext customer in line:\n");
    printf("Token %d - %s (%s)\n", c.token, c.name, c.service);
}

void displayQueue(void) {
    int i, pos;
    if (isEmpty()) {
        printf("\nNo customers are waiting.\n");
        return;
    }
    printf("\n%-5s %-7s %-20s %-18s\n", "Pos", "Token", "Name", "Service");
    printf("-----------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        pos = (front + i) % MAX_QUEUE;
        printf("%-5d %-7d %-20s %-18s\n", i + 1, queue[pos].token,
               queue[pos].name, queue[pos].service);
    }
    printf("Total waiting: %d of %d\n", count, MAX_QUEUE);
}

int main(void) {
    int choice;
    printf("==========================================\n");
    printf("    BANK TOKEN QUEUE MANAGEMENT SYSTEM\n");
    printf("==========================================\n");

    while (1) {
        printf("\n1. Issue Token\n");
        printf("2. Call Next Customer\n");
        printf("3. Display Waiting Queue\n");
        printf("4. Show Next Customer\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) break;
            clearInput();
            printf("\nInvalid choice. Please enter 1 to 5.\n");
            continue;
        }

        if (choice == 1) issueToken();
        else if (choice == 2) callNext();
        else if (choice == 3) displayQueue();
        else if (choice == 4) showNext();
        else if (choice == 5) break;
        else printf("\nInvalid choice. Please enter 1 to 5.\n");
    }

    printf("\n--- DAY SUMMARY ---\n");
    printf("Tokens issued     : %d\n", issued);
    printf("Customers served  : %d\n", served);
    printf("Still waiting     : %d\n", count);
    printf("\nThank you for using the Bank Token Queue Management System!\n");
    return 0;
}