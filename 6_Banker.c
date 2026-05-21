#include<stdio.h>

int main()
{
    int n, m, i, j, k;
    int alloc[10][10], max[10][10], need[10][10];
    int avail[10];
    int finish[10] = {0};
    int safeSeq[10];
    int count = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    // Allocation Matrix
    printf("Enter Allocation Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            scanf("%d", &alloc[i][j]);
        }
    }

    // Max Matrix
    printf("Enter Max Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            scanf("%d", &max[i][j]);
        }
    }

    // Available Resources
    printf("Enter Available Resources:\n");

    for(i = 0; i < m; i++)
    {
        scanf("%d", &avail[i]);
    }

    // Calculate Need Matrix
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // Banker Logic
    while(count < n)
    {
        int found = 0;

        for(i = 0; i < n; i++)
        {
            if(finish[i] == 0)
            {
                int possible = 1;

                for(j = 0; j < m; j++)
                {
                    if(need[i][j] > avail[j])
                    {
                        possible = 0;
                        break;
                    }
                }

                // Process can execute
                if(possible)
                {
                    for(j = 0; j < m; j++)
                    {
                        avail[j] += alloc[i][j];
                    }

                    safeSeq[count] = i;
                    count++;
                    finish[i] = 1;

                    found = 1;
                }
            }
        }

        // Unsafe State
        if(found == 0)
        {
            printf("\nSystem is NOT in Safe State");
            return 0;
        }
    }

    // Safe State
    printf("\nSystem is in Safe State");

    printf("\nSafe Sequence: ");

    for(i = 0; i < n; i++)
    {
        printf("P%d ", safeSeq[i]);
    }

    return 0;
}










































/*
# Banker's Algorithm — Short Explanation

## Theory

Banker’s Algorithm is a **deadlock avoidance algorithm** used in Operating Systems.

It checks:

> “Can all processes complete safely without deadlock?”

If yes:

* System is in **Safe State**

Otherwise:

* System is in **Unsafe State**

---

# Important Terms

| Term              | Meaning                                 |
| ----------------- | --------------------------------------- |
| Allocation Matrix | Resources currently allocated           |
| Max Matrix        | Maximum resources needed                |
| Need Matrix       | Remaining resources needed              |
| Available         | Free resources available                |
| Safe Sequence     | Order in which processes execute safely |

---

# Formula

## Need Matrix

Need = Max - Allocation

---

# Short Code Explanation

## 1. Input

User enters:

* Number of processes
* Number of resources
* Allocation matrix
* Max matrix
* Available resources

---

# 2. Calculate Need Matrix

```c id="dwy6qb"
need[i][j] = max[i][j] - alloc[i][j];
```

Remaining resources required by process.

---

# 3. Finish Array

```c id="rlq1r0"
finish[10] = {0};
```

* `0` → process not completed
* `1` → process completed

---

# 4. Banker Logic

```c id="jlwm3e"
while(count < n)
```

Runs until all processes complete.

---

# 5. Check Process Execution

```c id="m64j7n"
if(need[i][j] > avail[j])
```

If needed resources are greater than available:

* process cannot execute.

Otherwise:

* process executes safely.

---

# 6. Release Resources

```c id="8cx8r9"
avail[j] += alloc[i][j];
```

After process completes:

* allocated resources return to system.

---

# 7. Safe Sequence

```c id="z8x58w"
safeSeq[count] = i;
```

Stores safe execution order.

Example:

```text id="6lup5s"
P1 → P3 → P0 → P2
```

---

# 8. Unsafe State

```c id="ph5tx0"
if(found == 0)
```

No process can execute safely.

System enters unsafe state.

---

# Output

## Safe State

```text id="yu2ujd"
System is in Safe State
```

## Unsafe State

```text id="d03m5g"
System is NOT in Safe State
```

---

# Advantages

* Avoids deadlock
* Ensures safe resource allocation

---

# Disadvantages

* Complex for large systems
* Needs maximum resource information beforehand

*/