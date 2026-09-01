#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    printf("Assignment 1 by <insert name here>\n");
    printf("The argc parameter is %d\n", argc);
    printf("The first argv parameter is %s\n", argv[0]);
    printf("The second argv parameter is %s\n", argv[1]);

    FILE *file = fopen("/proc/version", "r");

    if (file == NULL){
        return 1;
    }

    int character;

    printf("--- System Report---");
    printf("\n");
    printf("Kernel: ");

    while((character = fgetc(file)) != EOF){
        
        putchar(character);
        
    }

    fclose(file);

    FILE *file2 = fopen("/proc/cpuinfo", "r");

      if (file2 == NULL){
        return 1;
    }

    char buff[256];

    printf("CPU: ");



    while((fgets(buff, sizeof(buff), file2)) != NULL){

        char *mn;
    
        mn = strstr(buff, "Intel(R)");

        if (mn){
        printf("%s", buff);

        break;
    }


    }


    fclose(file2);


    
    FILE *file3 = fopen("/sys/class/dmi/id/product_name", "r");

    if (file3 == NULL){
        return 1;
    }

    int character3;

    while((character3 = fgetc(file3)) != EOF){
        
        putchar(character3);
        
    }

    fclose(file3);

    return 0;
}