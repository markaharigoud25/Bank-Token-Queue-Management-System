# Bank Token Queue Management System

A console-based bank customer token management program developed in **C** using an **array-based circular queue** and the **First In, First Out (FIFO)** principle.

## Project overview

The program organizes customers waiting for bank services. Each customer receives a token and joins the rear of the queue. Bank staff call customers from the front, ensuring service in arrival order.

This is a Project Based Learning (PBL) project for **Advanced Data Structures (25CS21001)**.

## Features
- Issue sequential token numbers starting from **101**.
- Store customer name and requested bank service.
- Manage up to **5 waiting customers** using a circular queue.
- Call and remove the next customer (dequeue).
- Display the complete waiting queue.
- View the next customer without removing them (peek).
- Estimate waiting time as **customers ahead × 5 minutes**.
- Prevent queue overflow and underflow.
- Display a day-end summary of tokens issued, customers served, and customers still waiting.

## Bank services
1. Cash Deposit
2. Cash Withdrawal
3. Loan Enquiry
4. Account Opening

## Data structures and concepts
- Circular queue using an array
- FIFO ordering
- C structures (struct Customer)
- Arrays, functions, loops, and conditional statements
- Queue operations: enqueue(), dequeue(), peek(), isEmpty(), and isFull()
- Modulus operator (%) for circular movement

## Requirements
- C compiler supporting C99 or later (GCC recommended)
- Windows, Linux, or macOS
- No external libraries or network connection required

## Compile and run
### Linux / macOS
```bash
gcc bank_token_queue.c -o bank_token_queue
./bank_token_queue
```
### Windows (MinGW GCC)
```bash
gcc bank_token_queue.c -o bank_token_queue.exe
bank_token_queue.exe
```

You can also open the source file in Code::Blocks, Dev-C++, or VS Code with a C compiler configured.

## Menu
1. Issue Token
2. Call Next Customer
3. Display Waiting Queue
4. Show Next Customer
5. Exit

## Queue working principle
- **Enqueue:** a new customer is added at the rear.
- **Dequeue:** the customer at the front is called and removed.
- **Peek:** shows the front customer without removing them.
- **Circular movement:** front and rear positions wrap around using the modulo operator.

Enqueue and dequeue take **O(1)** time. Displaying the waiting queue takes **O(n)** time, where n is the number of waiting customers.

## Project team
- M. Hariteja Goud
- P. Charan
- S. Srishanth

**Guided by:** Ms. D. Subhashini, Sr. Assistant Professor, Cyber Security

**Institution:** Geethanjali College of Engineering and Technology (Autonomous)

**Academic year:** 2026–2027

## Future scope
The current project is a single-process console application. It can be extended with persistent customer records, a graphical user interface, multiple service counters, and database support.