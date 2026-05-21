#include<stdio.h>

int main()
{
    int pages[20], frames[10];
    int n, f, i, j;
    int k = 0, fault = 0, hit = 0, found;

    float hit_ratio, fault_ratio;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter pages: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize frames
    for(i = 0; i < f; i++)
    {
        frames[i] = -1;
    }

    // FIFO Logic
    for(i = 0; i < n; i++)
    {
        found = 0;

        // Check hit
        for(j = 0; j < f; j++)
        {
            if(frames[j] == pages[i])
            {
                found = 1;
                hit++;
                break;
            }
        }

        // Page Fault
        if(found == 0)
        {
            frames[k] = pages[i];

            k = (k + 1) % f;

            fault++;
        }

        // Print frames
        printf("\n");

        for(j = 0; j < f; j++)
        {
            printf("%d ", frames[j]);
        }
    }

    // Ratios
    hit_ratio = (float)hit / n;
    fault_ratio = (float)fault / n;

    printf("\n\nTotal Hits = %d", hit);
    printf("\nTotal Faults = %d", fault);

    printf("\nHit Ratio = %.2f", hit_ratio);
    printf("\nFault Ratio = %.2f", fault_ratio);

    return 0;
}


















































/*
# FIFO Page Replacement — Short Explanation

## Theory

FIFO (First In First Out) is a **Page Replacement Algorithm** used in Operating System memory management.

Rule:

> The page that entered memory first will be removed first.

Works like a queue:

```text id="e3agxh"
First In → First Out
```

---

# Important Terms

| Term        | Meaning              |
| ----------- | -------------------- |
| Page        | Data block in memory |
| Frame       | Memory slot          |
| Hit         | Page already present |
| Fault       | Page not present     |
| Hit Ratio   | Hits / Total Pages   |
| Fault Ratio | Faults / Total Pages |

---

# Formulas

## Hit Ratio

Hit\ Ratio = \frac{Hits}{Total\ Pages}

---

## Fault Ratio

Fault\ Ratio = \frac{Faults}{Total\ Pages}

---

# Short Code Explanation

## 1. Input

User enters:

* Number of pages
* Page reference string
* Number of frames

---

# 2. Initialize Frames

```c id="5yaxvq"
frames[i] = -1;
```

Initially all frames are empty.

---

# 3. FIFO Logic

```c id="jlwm6k"
for(i = 0; i < n; i++)
```

Checks pages one by one.

---

# 4. Check Hit

```c id="sl8vy5"
if(frames[j] == pages[i])
```

If page already exists:

* Hit occurs
* `hit++`

---

# 5. Page Fault

```c id="rhnk8d"
if(found == 0)
```

If page not found:

* Fault occurs
* Replace oldest page.

---

# 6. Replace Page

```c id="3m4owk"
frames[k] = pages[i];
```

Stores new page in frame.

---

# 7. Circular Update

```c id="vtj6hx"
k = (k + 1) % f;
```

Moves to next frame position.

FIFO order maintained.

---

# 8. Ratios

## Hit Ratio

```c id="k2cbq8"
hit_ratio = (float)hit / n;
```

Hit\ Ratio = \frac{Hits}{Total\ Pages}

---

## Fault Ratio

```c id="ud4c3h"
fault_ratio = (float)fault / n;
```

Fault\ Ratio = \frac{Faults}{Total\ Pages}

---

# Example

## Pages

```text id="7q7hls"
1 2 3 1 4 5
```

## Frames = 3

Execution:

| Page | Frames |
| ---- | ------ |
| 1    | 1 - -  |
| 2    | 1 2 -  |
| 3    | 1 2 3  |
| 1    | Hit    |
| 4    | 4 2 3  |
| 5    | 4 5 3  |

---

# Advantages

* Simple to implement
* Easy to understand

---

# Disadvantages

* May remove important pages
* Can give more faults sometimes (Belady’s Anomaly)

*/