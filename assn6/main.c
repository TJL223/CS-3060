
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>


#define max_factors 32
#define max_factorsPlusTwo 34


// AI helped me to learn concepts throughout the course of this assignment, including syntax rules. All code is written by me. 


int *trial_division(int n){ // The function needs to return a pointer
    int startcounter = 1; // starts at index 1, because this is where the actual numbers for factoring begins, while 0 will be the count of the factors. 
    int *factors; // pointer to the factor array

    factors = malloc((max_factors + 1) * sizeof(int)) ; // allocates additional memory for the array. It is max factors + 1, so that leaves room at index 0 for counting factors and enough room for each integer. 
    
    if (factors == NULL){
        //printf("Memory Allocation Failed");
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





// void *thread_function( void * arg){
//     int number = *(( int *) arg );
//     int *factorArray = trial_division(number);
//     return factorArray;
//     //return result; 
// }




struct shared_data {

    int input_buffer[20];
    //pthread_t compute_thread_id;
    //pthread_t output_thread_id;
    int *output_buffer[20];
    //int n;

     pthread_mutex_t input_mutex;
     pthread_mutex_t output_mutex;

    sem_t input_full;
    sem_t input_empty;

    sem_t output_full;
    sem_t output_empty;

    int input_head;
    int input_tail;
    int input_count;

    int output_head;
    int output_tail ;
    int output_count;
    int input_done;
    int output_finished;

};

void *compute_thread(void * arg){
    struct shared_data *data = (struct shared_data *)(arg);
    while (1){
        sem_wait(&data->input_full); 
        pthread_mutex_lock(&data->input_mutex);
        if (data-> input_done == 1 && data->input_count == 0){
            pthread_mutex_unlock(&data->input_mutex);
            break;
        }
        int reserved_num_to_be_read = data->input_head;
        data->input_head = (data->input_head + 1) % 20;
        data->input_count -= 1;
        pthread_mutex_unlock(&data->input_mutex);
        int retrieved_num = data->input_buffer[reserved_num_to_be_read];
        sem_post(&data->input_empty);
        int *factors =  trial_division(retrieved_num);
        if (factors == NULL){
            continue;
        }
        
        int *factorsPlusNumbers;
        factorsPlusNumbers = malloc((max_factorsPlusTwo) * sizeof(int));
        if (factorsPlusNumbers == NULL){
            free(factors);
            continue;
        }
        factorsPlusNumbers[0] = retrieved_num;
        factorsPlusNumbers[1] = factors[0];
        //factorsPlusNumbers[2] = factors[1];
        
        
        for (int i = 1; i <= factors[0]; i++){
            factorsPlusNumbers[i+1] = factors[i]; 
        }

        free(factors);
        sem_wait(&data->output_empty);
        pthread_mutex_lock(&data->output_mutex);
        int reserved_num_to_insert = data->output_tail;
        data->output_tail = (data->output_tail + 1) % 20;
        data->output_count += 1;
        pthread_mutex_unlock(&data->output_mutex);
        data->output_buffer[reserved_num_to_insert] = factorsPlusNumbers;
        sem_post(&data->output_full);

        

        //pthread_mutex_lock(&data->input_mutex);
        // if (data-> input_done == 1 && data->input_count == 0){
        //     pthread_mutex_unlock(&data->input_mutex);
        //     return NULL;
        // }
        //pthread_mutex_unlock(&data->input_mutex);
        

    }
        pthread_mutex_lock(&data->output_mutex);
        data->output_finished = 1;
        pthread_mutex_unlock(&data->output_mutex);
        sem_post(&data->output_full);

        return NULL;

}

void *output_thread(void * arg){
    printf("Assignment 6: Thread Synchronization Program by Trevor Lind\n");
    struct shared_data *data = (struct shared_data *)(arg);
    while(1){
        
        sem_wait(&data->output_full); 
        pthread_mutex_lock(&data->output_mutex);
        if (data-> output_finished == 1 && data->output_count == 0){
            pthread_mutex_unlock(&data->output_mutex);
            break;
        }
        int reserved_pos = data->output_head;
        data->output_head = (data->output_head + 1) % 20;
        data->output_count -= 1;
        pthread_mutex_unlock(&data->output_mutex);
        int * new_output =  data->output_buffer[reserved_pos];
        sem_post(&data->output_empty); 
        printf("%d: ", new_output[0]);
        for (int i = 2; i < new_output[1] +2; i++){
            printf("%d ", new_output[i]);
           
        }
         printf("\n");
         free(new_output);

    }
    return NULL;
}



int main(int argc, char *argv[]){

struct shared_data data;

//data = (struct shared_data){}

data.input_head = 0;
data.input_tail = 0;
data.input_count = 0;
data.output_head = 0;
data.output_tail = 0;
data.output_count = 0;
data.input_done = 0;
data.output_finished = 0;
//data.input_mutex = PTHREAD_MUTEX_INITIALIZER;
//data.output_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_init(&data.input_mutex, NULL);
pthread_mutex_init(&data.output_mutex, NULL);
sem_init(&data.input_full, 0, 0);
sem_init(&data.input_empty, 0, 20);

sem_init(&data.output_full, 0, 0);
sem_init(&data.output_empty, 0, 20);


    //pthread_t thread_id;
//int n = 25;
//int maxFactors = 4;
//int factors[maxFactors];
//int * count = trial_division(n);
// int input_buffer[20];
 pthread_t compute_thread_id;
 pthread_t output_thread_id;
// int *output_buffer[20];
 long n;

  if (argc < 2){
     printf("One command line argument needed.\n");
     return 1;
 }

  if(pthread_create(&compute_thread_id, NULL, compute_thread, &data) != 0){
    perror("Couldn't Create Thread");
    return 1;
 }

 if(pthread_create(&output_thread_id, NULL, output_thread, &data) != 0){
    perror("Couldn't Create Thread");
    return 1;

 }
     char *endpoint;
     for (int i = 0; i < argc - 1; i ++){// AI helped me to understand argc - 1. 1 is subtracted, because we don't want to acccount for the program name as a command line argument, only the integers. Code was written myself. 
        //n = atoi(argv[i + 1]); // convert each character from the command line after program name to integers. 
        
        
        n = strtol(argv[i+1], &endpoint, 10);
        if (endpoint == argv[i+1] || *endpoint != '\0'){
            printf("Only enter a digits\n");
            return 1;
        }
        sem_wait(&data.input_empty); 
        pthread_mutex_lock(&data.input_mutex);
        //data.input_buffer[i] = n; // store those integers in the array.
        int reserved_num_to_insert = data.input_tail;
        data.input_tail = (data.input_tail + 1) % 20;
        data.input_count += 1;
        pthread_mutex_unlock(&data.input_mutex);
        data.input_buffer[reserved_num_to_insert] = n;
        sem_post(&data.input_full);
     }

     pthread_mutex_lock(&data.input_mutex);
     data.input_done = 1;
     pthread_mutex_unlock(&data.input_mutex);
     sem_post(&data.input_full);

    if (pthread_join(compute_thread_id, NULL) != 0){
        perror("Error Joining Thread");
        return 1;
    }

     if (pthread_join(output_thread_id, NULL) != 0){
        perror("Error Joining Thread");
        return 1;
    }
 
 




// sem_t input_full;
// sem_t input_empty;

// sem_t output_full;
// sem_t output_empty;

// int input_head = 0;
// int input_tail = 0;
// int input_count = 0;

// int output_head = 0;
// int output_tail = 0;
// int output_count = 0;


// int * threadArray[100]; // where the return pointer gets stored
// void * pointer[100]; // temporary variable to hold a void pointer to satisfy pthread_join

// for (int i = 0; i < argc -1; i++){
//     if(pthread_create(&threadIdArray[i], NULL, thread_function, &array[i]) != 0){
//     perror("Couldn't Create Thread");
//     return 1;
//     }
    
// }

// for (int i = 0; i < argc -1; i++){
//     if (pthread_join(threadIdArray[i], &pointer[i]) != 0){
//         perror("Error Joining Thread");
//         return 1;
//     }
//     threadArray[i] = pointer[i]; 
// }

// // if(pthread_create(&thread_id, NULL, thread_function, &n) != 0){
// //     perror("Couldn't Create Thread");
// //     return 1;
// // }
 

// // if (pthread_join(thread_id, &pointer) !=0 ){
// //     perror("Error Joining Thread");
// //     return 1;
// // }

// // threadArray = pointer; // puts the address from the void pointer, into the int pointer threadArray. 

// // for (int i = 0; i < *threadArray; i++){
// //     printf("%d ", threadArray[i+1]);
// // }


// printf("Assignment 5: Multithreaded Factor Finder by Trevor Lind\n");
// for (int l = 0; l < argc - 1; l++){
//     printf("%d: ", array[l]);
//     for (int m = 1; m <= threadArray[l][0]; m++){ // AI helped me to understand the syntax of using a pointer of an array, to access the element of another array using [l][m]. In this case, we are checking the value stored at 0, which is the factor count
//         printf("%d ", threadArray[l][m]); // Accessing the factors themself in the thread array. 
//     }
//     printf("\n");
// }


// printf("\n");
//free(threadArray);
}