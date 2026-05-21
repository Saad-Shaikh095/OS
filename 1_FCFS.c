#include<stdio.h>

int main()
{
    int n, i, j;
    int at[10], bt[10], ct[10], tat[10], wt[10], p[10];
    int temp;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("Enter Arrival Time for P%d: ", p[i]);
        scanf("%d", &at[i]);

        printf("Enter Burst Time for P%d: ", p[i]);
        scanf("%d", &bt[i]);
    }

    // Sorting according to Arrival Time
    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(at[i] > at[j])
            {
                // Swap arrival time
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                // Swap burst time
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                // Swap process number
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculate Completion Time
    ct[0] = at[0] + bt[0];

    for(i = 1; i < n; i++)
    {
        if(ct[i-1] < at[i])
        {
            ct[i] = at[i] + bt[i];
        }
        else
        {
            ct[i] = ct[i-1] + bt[i];
        }
    }

    // Calculate TAT and WT
    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    // Output
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i], at[i], bt[i],
               ct[i], tat[i], wt[i]);
    }

    return 0;
}






/*
This program is an implementation of **FCFS (First Come First Serve) CPU Scheduling Algorithm** in C language.

In FCFS:

* The process which arrives first gets executed first.
* It is a **non-preemptive scheduling algorithm**.
* Processes are executed according to their **Arrival Time (AT)**.

---

# FCFS Scheduling Theory

## What is FCFS?

FCFS means:

> “The process that comes first in the ready queue gets CPU first.”

Just like standing in a line:

* First person in line → served first
* Second person → served second

---

# Important Terms

| Term                  | Meaning                             |
| --------------------- | ----------------------------------- |
| AT (Arrival Time)     | Time at which process enters system |
| BT (Burst Time)       | CPU execution time required         |
| CT (Completion Time)  | Time when process finishes          |
| TAT (Turnaround Time) | Total time spent in system          |
| WT (Waiting Time)     | Time process waits before execution |

---

# Formulas Used

## Completion Time (CT)

If CPU is free:
[
CT = AT + BT
]

Otherwise:
[
CT = Previous\ CT + BT
]

---

## Turnaround Time (TAT)

TAT = CT - AT

Meaning:

* Total time from arrival till completion

---

## Waiting Time (WT)

WT = TAT - BT

Meaning:

* Time process waits in ready queue

---

# Line-by-Line Explanation

---

## Header File

```c
#include<stdio.h>
```

Used for:

* `printf()`
* `scanf()`

---

# Main Function

```c
int main()
```

Program execution starts here.

---

# Variable Declaration

```c
int n, i, j;
int at[10], bt[10], ct[10], tat[10], wt[10], p[10];
int temp;
```

## Explanation

| Variable | Purpose              |
| -------- | -------------------- |
| n        | Number of processes  |
| i, j     | Loop variables       |
| at[]     | Arrival Time         |
| bt[]     | Burst Time           |
| ct[]     | Completion Time      |
| tat[]    | Turnaround Time      |
| wt[]     | Waiting Time         |
| p[]      | Process numbers      |
| temp     | Used during swapping |

---

# Input Number of Processes

```c
printf("Enter number of processes: ");
scanf("%d", &n);
```

User enters total processes.

Example:

```text
4
```

---

# Input Arrival and Burst Time

```c
for(i = 0; i < n; i++)
{
    p[i] = i + 1;
```

Assign process numbers:

* P1
* P2
* P3

---

```c
printf("Enter Arrival Time for P%d: ", p[i]);
scanf("%d", &at[i]);
```

Input arrival time.

---

```c
printf("Enter Burst Time for P%d: ", p[i]);
scanf("%d", &bt[i]);
```

Input burst time.

---

# Sorting According to Arrival Time

```c
for(i = 0; i < n - 1; i++)
{
    for(j = i + 1; j < n; j++)
```

This is **Bubble Sort style sorting**.

Purpose:

* Arrange processes in increasing order of arrival time.

---

# Condition for Swapping

```c
if(at[i] > at[j])
```

If earlier process has larger arrival time:

* Swap them.

---

# Swapping Arrival Time

```c
temp = at[i];
at[i] = at[j];
at[j] = temp;
```

---

# Swapping Burst Time

```c
temp = bt[i];
bt[i] = bt[j];
bt[j] = temp;
```

Important because:

* BT must remain connected to correct process.

---

# Swapping Process Number

```c
temp = p[i];
p[i] = p[j];
p[j] = temp;
```

So process names also remain correct.

---

# Calculate Completion Time

## First Process

```c
ct[0] = at[0] + bt[0];
```

Because first process starts immediately.

Example:

* AT = 0
* BT = 5

CT = 5

---

# Remaining Processes

```c
for(i = 1; i < n; i++)
```

Loop for remaining processes.

---

# CPU Idle Condition

```c
if(ct[i-1] < at[i])
```

Meaning:

* Previous process finished
* Next process has not arrived yet

So CPU waits.

---

# CT Calculation if CPU Idle

```c
ct[i] = at[i] + bt[i];
```

Process starts when it arrives.

---

# Normal FCFS Execution

```c
else
{
    ct[i] = ct[i-1] + bt[i];
}
```

Process starts immediately after previous process.

---

# Calculate TAT and WT

```c
tat[i] = ct[i] - at[i];
```

TAT = CT - AT

---

```c
wt[i] = tat[i] - bt[i];
```

WT = TAT - BT

---

# Output Section

```c
printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
```

Print table headings.

---

# Printing Values

```c
printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
```

Displays:

* Process Number
* Arrival Time
* Burst Time
* Completion Time
* Turnaround Time
* Waiting Time

---

# Example

Suppose input:

| Process | AT | BT |
| ------- | -- | -- |
| P1      | 0  | 4  |
| P2      | 1  | 3  |
| P3      | 2  | 2  |

---

## CT Calculation

### P1

CT = 0 + 4 = 4

### P2

CT = 4 + 3 = 7

### P3

CT = 7 + 2 = 9

---

## TAT

| Process | Formula | Result |
| ------- | ------- | ------ |
| P1      | 4 − 0   | 4      |
| P2      | 7 − 1   | 6      |
| P3      | 9 − 2   | 7      |

---

## WT

| Process | Formula | Result |
| ------- | ------- | ------ |
| P1      | 4 − 4   | 0      |
| P2      | 6 − 3   | 3      |
| P3      | 7 − 2   | 5      |

---

# Advantages of FCFS

* Simple to understand
* Easy to implement
* Fair according to arrival order

---

# Disadvantages of FCFS

* Causes **Convoy Effect**

  * Small processes wait behind large process
* Average waiting time may become high
* Not efficient for modern systems

*/