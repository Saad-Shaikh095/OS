#include <stdio.h>

// Global variables
int rc = 0;      // reader count
int mutex = 1;   // semaphore for rc
int db = 1;      // semaphore for database

// DOWN operation for mutex
void down_mutex() {
    while(mutex == 0);   // wait
    mutex = 0;
}

// UP operation for mutex
void up_mutex() {
    mutex = 1;
}

// DOWN operation for database
void down_db() {
    while(db == 0);      // wait
    db = 0;
}

// UP operation for database
void up_db() {
    db = 1;
}

// Reader function
void Reader(int id) {

    down_mutex();

    rc = rc + 1;

    if(rc == 1)
        down_db();   // first reader locks DB

    up_mutex();

    // Critical Section
    printf("Reader %d is reading\n", id);

    down_mutex();

    rc = rc - 1;

    if(rc == 0)
        up_db();     // last reader unlocks DB

    up_mutex();
}

// Writer function
void Writer(int id) {

    down_db();

    // Critical Section
    printf("Writer %d is writing\n", id);

    up_db();
}

// Main function
int main() {

    Reader(1);
    Reader(2);
    Writer(1);
    Reader(3);

    return 0;
}











































/*
# Readers-Writers Problem — Short Explanation

## Theory

The Readers-Writers problem is a synchronization problem in Operating System.

It controls access to shared data:

* Multiple readers can read at same time.
* Only one writer can write at a time.
* Writer gets exclusive access.

---

# Important Variables

| Variable | Meaning                    |
| -------- | -------------------------- |
| rc       | Reader count               |
| mutex    | Semaphore for reader count |
| db       | Semaphore for database     |

---

# Semaphore Meaning

| Value | Meaning       |
| ----- | ------------- |
| 1     | Resource free |
| 0     | Resource busy |

---

# Functions Used

## DOWN Operation

```c id="rmg6e8"
while(mutex == 0);
mutex = 0;
```

* Waits until resource becomes free.
* Locks resource.

Also called:

```text id="tlz4f5"
wait()
```

---

## UP Operation

```c id="q7k1t8"
mutex = 1;
```

* Releases resource.

Also called:

```text id="6uvsah"
signal()
```

---

# Reader Function

## Step 1: Lock mutex

```c id="tbk1nq"
down_mutex();
```

Prevents multiple readers from changing `rc` together.

---

## Step 2: Increase Reader Count

```c id="nh6v3m"
rc = rc + 1;
```

---

## Step 3: First Reader Locks Database

```c id="j6cg81"
if(rc == 1)
    down_db();
```

If first reader enters:

* writer cannot access DB.

---

## Step 4: Reading

```c id="06u3dx"
printf("Reader %d is reading\n", id);
```

Critical section.

---

## Step 5: Decrease Reader Count

```c id="1g5yq9"
rc = rc - 1;
```

---

## Step 6: Last Reader Unlocks DB

```c id="m7vk3j"
if(rc == 0)
    up_db();
```

When last reader exits:

* writer can access DB.

---

# Writer Function

## Step 1: Lock Database

```c id="lmfqto"
down_db();
```

Writer gets exclusive access.

---

## Step 2: Writing

```c id="8en85e"
printf("Writer %d is writing\n", id);
```

Critical section.

---

## Step 3: Unlock Database

```c id="5qebwv"
up_db();
```

Database becomes free.

---

# Main Function

```c id="s3if25"
Reader(1);
Reader(2);
Writer(1);
Reader(3);
```

Execution order:

* Reader 1 reads
* Reader 2 reads
* Writer 1 writes
* Reader 3 reads

---

# Advantages

* Multiple readers can access simultaneously
* Efficient data sharing

---

# Disadvantages

* Writers may starve if readers continuously enter

*/