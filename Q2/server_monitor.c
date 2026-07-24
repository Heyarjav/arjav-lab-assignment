#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <time.h>

#define CHILDREN 3


pid_t children[CHILDREN];


void terminate_child(int signal)
{
    printf("\nTimeout detected. Terminating child processes...\n");

    for(int i = 0; i < CHILDREN; i++)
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

    printf("Parent process started. PID: %d\n", getpid());


    for(int i = 0; i < CHILDREN; i++)
    {
        pid_t pid = fork();


        if(pid == 0)
        {
            printf("Child process created. PID: %d\n", getpid());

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
                printf("Child %d completed execution\n", getpid());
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


    for(int i = 0; i < CHILDREN; i++)
    {
        waitpid(children[i], NULL, 0);
        printf("Child process %d cleaned successfully\n", children[i]);
    }


    printf("All child processes handled. Server stable.\n");

    return 0;
}

