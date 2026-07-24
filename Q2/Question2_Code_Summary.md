# Question 2: Web Server Child Process Monitoring System

## Problem Statement

A web server occasionally becomes unresponsive due to excessive child processes.

Design a C program that:

- Creates child processes using `fork()`.
- Monitors their execution.
- Prevents zombie processes.
- Terminates unresponsive child processes using appropriate signals.

---

# Solution Approach

The program creates three child processes using `fork()`. Two child processes complete normally, while one child simulates an unresponsive process by running indefinitely. The parent process monitors all children and uses an alarm timer to detect delays. If a child exceeds the allowed execution time, the parent sends a termination signal (`SIGTERM`). Finally, `waitpid()` collects the terminated child processes to prevent zombie processes.

---

# C Program

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define CHILDREN 3

pid_t children[CHILDREN];

void terminate_child(int sig)
{
    printf("\nTimeout detected. Terminating unresponsive child process...\n");

    for(int i=0; i<CHILDREN; i++)
    {
        if(children[i] > 0)
        {
            kill(children[i], SIGTERM);
        }
    }
}

int main()
{
    signal(SIGALRM, terminate_child);

    printf("Parent Process Started. PID = %d\n", getpid());

    for(int i=0; i<CHILDREN; i++)
    {
        pid_t pid = fork();

        if(pid == 0)
        {
            printf("Child Process Created. PID = %d\n", getpid());

            if(i == 2)
            {
                printf("Child %d is unresponsive...\n", getpid());

                while(1)
                {
                    sleep(1);
                }
            }
            else
            {
                sleep(3);
                printf("Child %d completed successfully.\n", getpid());
                exit(0);
            }
        }
        else if(pid > 0)
        {
            children[i] = pid;
        }
        else
        {
            perror("fork failed");
            exit(1);
        }
    }

    alarm(5);

    for(int i=0; i<CHILDREN; i++)
    {
        waitpid(children[i], NULL, 0);
        printf("Child %d cleaned successfully.\n", children[i]);
    }

    printf("\nAll child processes handled successfully.\n");

    return 0;
}
```

---

# Files Created During the Lab

- server_monitor.c
- server_monitor (compiled executable)
- Question2_Code_Summary.md
- Question2_Command_Execution_Explanation.txt

---

# Linux System Calls Used

## fork()

Creates a new child process from the parent process.

## waitpid()

Waits for child processes to finish and removes them from the process table, preventing zombie processes.

## signal()

Registers a signal handler for handling timeout events.

## alarm()

Starts a timer that sends `SIGALRM` after the specified number of seconds.

## kill()

Sends `SIGTERM` to terminate unresponsive child processes.

## sleep()

Pauses execution to simulate processing time.

## exit()

Terminates the current child process.

---

# How Process Creation, Waiting, and Signal Handling Work Together

### Process Creation

The parent creates multiple child processes using `fork()`. Each child executes independently.

### Monitoring

The parent stores child process IDs and monitors their execution. An alarm timer detects processes that exceed the allowed execution time.

### Signal Handling

When the timer expires, the signal handler is invoked and sends `SIGTERM` to terminate any unresponsive child processes.

### Waiting

The parent calls `waitpid()` for each child process. This collects the child's exit status and removes it from the process table, preventing zombie processes.

---

# Conclusion

The program demonstrates process creation using `fork()`, process monitoring, signal-based termination of unresponsive child processes, and zombie prevention using `waitpid()`. Together, these techniques improve the stability and reliability of a web server.
