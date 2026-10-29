
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>


#define max_factors 32


// AI helped me to learn concepts throughout the course of this assignment, including syntax rules. All code is written by me. 


int *trial_division(int n){ // The function needs to return a pointer
    int startcounter = 1; // starts at index 1, because this is where the actual numbers for factoring begins, while 0 will be the count of the factors. 
    int *factors; // pointer to the factor array

    factors = malloc((max_factors + 1) * sizeof(int)) ; // allocates additional memory for the array. It is max factors + 1, so that leaves room at index 0 for counting factors and enough room for each integer. 
    
    if (factors == NULL){
        printf("Memory Allocation Failed");
        return NULL;
    }
    int factorCount = 0; // Counts the number of factors, and will later store them at index 0. 

    for (int d = 2; d * d <= n && startcounter < max_factors + 1 ; d ++) { // Factoring algorithm logic
        while ( n % d == 0 && startcounter < max_factors + 1 ) {
            factors [startcounter ++] = d;
            n /= d;
            factorCount ++; // A factor is counted each time it is found. 
            }
            }
            if ( n > 1 && startcounter < max_factors + 1) {
                factors[startcounter ++] = n;
                factorCount ++; // count the factor again. 
                
                }
                factors[0] = factorCount; // store the counted factors at index 0. 
                return factors; // Return factors returns a pointer to the array factors
            
}





void *thread_function( void * arg){
    int number = *(( int *) arg );
    int *factorArray = trial_division(number);
    return factorArray;
    //return result; 
}








int main(int argc, char *argv[]){
//pthread_t thread_id;
//int n = 25;
//int maxFactors = 4;
//int factors[maxFactors];
//int * count = trial_division(n);
int array[100];
pthread_t threadIdArray[100];
int n;
int * threadArray[100]; // where the return pointer gets stored
void * pointer[100]; // temporary variable to hold a void pointer to satisfy pthread_join

if (argc < 2){
    printf("One command line argument needed.\n");
    return 1;
}else{
    for (int i = 0; i < argc - 1; i ++){// AI helped me to understand argc - 1. 1 is subtracted, because we don't want to acccount for the program name as a command line argument, only the integers. Code was written myself. 
        n = atoi(argv[i + 1]); // convert each character from the command line after program name to integers. 
        array[i] = n; // store those integers in the array.
    }
}

for (int i = 0; i < argc -1; i++){
    if(pthread_create(&threadIdArray[i], NULL, thread_function, &array[i]) != 0){
    perror("Couldn't Create Thread");
    return 1;
    }
    
}

for (int i = 0; i < argc -1; i++){
    if (pthread_join(threadIdArray[i], &pointer[i]) != 0){
        perror("Error Joining Thread");
        return 1;
    }
    threadArray[i] = pointer[i]; 
}

// if(pthread_create(&thread_id, NULL, thread_function, &n) != 0){
//     perror("Couldn't Create Thread");
//     return 1;
// }
 

// if (pthread_join(thread_id, &pointer) !=0 ){
//     perror("Error Joining Thread");
//     return 1;
// }

// threadArray = pointer; // puts the address from the void pointer, into the int pointer threadArray. 

// for (int i = 0; i < *threadArray; i++){
//     printf("%d ", threadArray[i+1]);
// }


printf("Assignment 5: Multithreaded Factor Finder by Trevor Lind\n");
for (int l = 0; l < argc - 1; l++){
    printf("%d: ", array[l]);
    for (int m = 1; m <= threadArray[l][0]; m++){ // AI helped me to understand the syntax of using a pointer of an array, to access the element of another array using [l][m]. In this case, we are checking the value stored at 0, which is the factor count
        printf("%d ", threadArray[l][m]); // Accessing the factors themself in the thread array. 
    }
    printf("\n");
}


// printf("\n");
//free(threadArray);
}