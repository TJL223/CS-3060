#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h> 
int main(int argc, char *argv[]) {

    int counter = 0;
    int child = fork();
    //printf("Assignment 2 by <I copied the code and didn’t change the name>\n");
    if (child == 0){
        printf("This is the child");
        printf("\n");
        printf(" Child Counter = ");
        counter -= 1;
        printf("%d\n", counter);
        printf("Child Counter Memory Location: ");
        printf("%p\n", &counter);

        if (argc == 1){
            printf("Program Terminated\n");
            return 0;
        }else if (argc == 2){
            if(execlp(argv[1], argv[1], (char *)NULL) == -1){
                printf("execlp failed\n");
                return -1;
            }
        }else if (argc > 2){
            if(execvp(argv[1], argv + 1) == -1){
                printf("execvp failed\n");
                return -1;
            }
        }
    }
    else{
        int status;
        printf("This is the parent");
        printf("\n");
        waitpid(child, &status, 0);
        if (WIFEXITED(status) == 1){
            printf("Exit Status: ");
            printf("%d\n",WEXITSTATUS(status));
            printf("Parent Counter: ");
            printf("%d\n", counter);

        }
        printf("Parent Counter Memory Location: ");
        printf("%p\n", &counter);
    }
return 0;
}