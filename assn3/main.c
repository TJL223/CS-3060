#include <stdio.h>
#include <unistd.h>

// I used AI to help me understand concepts, not copy code. I used it as a tutor to give hints, and learn the basics of the assignment, but I wrote all code myself. 


void fifo(int jobNum, int subTime[], int runTime[], float *averageTurnAround, float *averageResponseTime, float *averageWaitTime){

    int fifoClock = 0;
    int responseTimeCount = 0;
    //float averageTurnAround = 0;
    //float averageResponseTime = 0;
    int turnAroundTimes = 0;
    int waitTime = 0;
    //float averageWaitTime = 0;

    for (int i = 0; i < jobNum; i ++){
        if (fifoClock < subTime[i]){

            fifoClock = subTime[i];
            
        }

        responseTimeCount += fifoClock - subTime[i];
        //averages += responseTimeCount / jobNum;
        fifoClock += runTime[i];
        turnAroundTimes += fifoClock - subTime[i];
        waitTime += (fifoClock - subTime[i]) - runTime[i];
         

    }
    *averageResponseTime = (float)responseTimeCount / jobNum;
    *averageTurnAround = (float)turnAroundTimes / jobNum;
    *averageWaitTime = (float)waitTime / jobNum;

}

void roundRobin(int jobnum, int subTime[], int runTime[],  // subTime is the arrival of the job, runTime is how long the job runs, jobnum is the number of jobs, remaining time is how much longer a job has to run
                int remainingTime[],
                float *averageTurnAround,
                float *averageResponseTime,
                float *averageWaitTime) {
    
    //printf("Entering Round robin");
    //printf("\n");

    int roundRobinClock = 0; // Tracks the total time of all jobs

    int readyQueue[100]; // Implement the queue to store jobs
    int frontQueue = 0; // represents the part of the queue where jobs that are done will be stored
    int backQueue = 0; // represents the part of the queue where new jobs will be stored
    int jobsFinished = 0; // represents the jobs that are currently done
    int curJob = 0;
    int jobArrived[100]; // a boolean style array that tells whether a job has arrived in the queue
    int earlyArrivalTime; // earliest arrival time of the job
    int foundArrival;
    int firstJobRun[100] = {0}; // keeps track of the jobs that have run for the first time. Stores the time.
    int hasrun[100] = {0}; // checks if the job has even ran. Flags 1 for true, or 0 for false
    int responseTimeCount = 0;
    int turnAroundTimes = 0;
    int waitTime = 0;
    int completionTime[100] = {0}; // stores time of when job has finished (completion time)
    

    for (int i = 0; i < jobnum; i++){
        jobArrived[i] = 0; // Says that a job has not yet arrived
        //earlyArrivalTime = subTime[i];
            remainingTime[i] = runTime[i];
            if (subTime[i] <= roundRobinClock){ // If the arrival time is less than or equal to the CPU clock
                readyQueue[backQueue] = i; // Add a job to the back of the queue
                backQueue ++; // back of queue advances to make room for more jobs
                jobArrived[i] = 1; // Now that there is a job in the queue, a job has arrived
            }
    }

    //readyQueue[backQueue] = 0; // Back queue is where new jobs get inserted. 
    while (frontQueue < backQueue || jobsFinished < jobnum){ // if there are still items in the queue, or there are still jobs awaiting
        if (frontQueue == backQueue){ // if the queue is empty. 
            foundArrival = 0; // counter for finding that there are new jobs arriving
            for (int i = 0; i < jobnum; i++){
                 if (jobArrived[i]== 0){ // if the job hasn't yet arrived
                    if (foundArrival == 0){ // Then this is the first unnarived job encountered
                        earlyArrivalTime = subTime[i]; // The job's arrival time is added to the early arrival time
                        foundArrival = 1; // we have found an arrival, so so equal to 1
                    }
                    else{
                        if(subTime[i] < earlyArrivalTime){ // if the arrival time of the job is less than the early arrival time
                            
                            earlyArrivalTime = subTime[i]; // jobs arrival time is added to early arrival time

                        } // if the current job's arrival time is less than the earliest arrival time
                    
                    }
                }
                
            }
            roundRobinClock = earlyArrivalTime; // Sets the CPU clock to the earliest arrival times of the job
            //printf("CPU Clock after assignment %d", roundRobinClock);
            for (int i = 0; i < jobnum; i++){ // loops through jobs
                if(roundRobinClock >= subTime[i] && jobArrived[i] == 0){ // if the CPU clock is greater than the current jobs arrival time, and the job has not yet arrived yet
                    readyQueue[backQueue] = i; // Move the next job that arrives to the back of the queue
                    backQueue ++; // Increment the back of the queue
                    jobArrived[i] = 1; // a job has finally arrived

                }
            }
        }
        curJob = readyQueue[frontQueue]; // job from front of queue is retrieved
        if(hasrun[curJob] == 0){ // If the current job has not run
            firstJobRun[curJob] = roundRobinClock; // set that job to whatever the CPU clock is
            hasrun[curJob] = 1; // set that the job has now run
            responseTimeCount += firstJobRun[curJob] - subTime[curJob]; // calculates the response time by subtracting the first job's run and subtracts the arrival time
        }
        frontQueue ++; // the queue moves forward to the next position where the next job to run will be
        if (100 < remainingTime[curJob]){  // 100 is time quantum
            remainingTime[curJob] -= 100; // job runs for 100 ms, and is subtracted from the remaining time
            roundRobinClock += 100; // The 100 seconds gets added to the overal CPU timer
            for (int i = 0; i < jobnum; i ++){ // loop through each job
                if (subTime[i] <= roundRobinClock && jobArrived[i] == 0){ // This checks whether a job has arrived yet. If it hasn't, then new jobs are able to be added to the queue
                    readyQueue[backQueue] = i; // add job to the queue so that it is ready for work
                    backQueue ++; // make room for new arriving jobs
                    jobArrived[i] = 1; // a new job has arrived in the queue, so the counter increases. 
                }
            }
            //printf("CPU Clock: %d", roundRobinClock);
            //printf("\n");
             if (remainingTime[curJob] > 0){ // if the remaining time of the current job is greater than 0, meaning it still has work
                readyQueue[backQueue] = curJob; // The job that is not yet finished goes to the back of the queue until it is ready to finish its job later. 
                backQueue ++; // Back of the queue advances to make room for other jobs that are not finished yet. 
             }
        }
         else if (remainingTime[curJob] <= 100){ // Condition that checks for whether the current job is less than or equal to the time quantum
            roundRobinClock += remainingTime[curJob]; // immediately set the CPU clock to the current job's remaining time
            for (int i = 0; i < jobnum; i++){ // loop to check each job
                if (subTime[i] <= roundRobinClock && jobArrived[i] == 0 ){ // Finds jobs that have arrived, but have not yet been added to the queue
                    readyQueue[backQueue] = i; // add that job to the queue so that it is ready for work
                    backQueue ++; // make room for more jobs in the back of the queue as they arrive
                    jobArrived[i] = 1; // a new job has now arrived in the queue, so increment the counter. 
            }

            }

            *averageResponseTime = (float)responseTimeCount / jobnum; // caluclatese the average response time
                
            remainingTime[curJob] = 0; // sets the remianing time of the current job to 0, indicating completion
            jobsFinished += 1; // job is now finished
            completionTime[curJob] = roundRobinClock; // the completion time is determined by what is on the current CPU clock. 
            turnAroundTimes += completionTime[curJob] - subTime[curJob]; // calculates the turn around time by subtracting the completion time from the arrival time.
            *averageTurnAround = (float)turnAroundTimes / jobnum; // calculates the average turn around time
            waitTime += (roundRobinClock - subTime[curJob]) - runTime[curJob]; // calculates the wait time by subtracting the CPU clock from the arrival time of the current job, and then subtracting that from the run time of the current job
            *averageWaitTime = (float)waitTime / jobnum; // calculates the average wait time

            //printf("CPU Time:  %d", roundRobinClock);
            //printf("\n");
            //printf("Job %d", curJob);
        }
    }
}



int main(int argc, char *argv[]) {
    printf("Assignment 3: Process Schedule Simulator by Trevor Lind\n");
    int subTime[100];
    int runTime[100];
    int jobNum = 0;
    int cpuClockFifo = 0; 
    float averageResponseTime = 0;
    float averageTurnAround = 0;
    float averageWaitTime = 0;
    int remainingTime[100];

    FILE *fp = stdin;
    if(argc > 1){
        fp = fopen(argv[1], "r");
    }
        if (fp == NULL){
            perror("Failure to open file");
            return -1;
        }

    while (jobNum < 100 && fscanf(fp, "%d%d", &subTime[jobNum], &runTime[jobNum]) == 2){
        //printf("Job #%d: Submission: %d, Runtime : %d\n",jobNum, subTime[jobNum], runTime[jobNum]);
         jobNum ++;
         
    }
    //printf("Number of jobs: %d\n", jobNum);
    printf("FIFO\n");
    fifo(jobNum, subTime, runTime, &averageTurnAround, &averageResponseTime, &averageWaitTime);
    printf("Average Response Time%.2f Average Turn Around %.2f, Average Wait time %.2f", averageResponseTime, averageTurnAround, averageWaitTime);
    printf("\n");
    printf("Round Robin with Time Quantum of 100\n");
    roundRobin( jobNum, subTime, runTime, remainingTime, &averageTurnAround, &averageResponseTime, &averageWaitTime);
    printf("Average Response Time%.2f Average Turn Around %.2f, Average Wait time %.2f", averageResponseTime, averageTurnAround, averageWaitTime);
    printf("\n");


    
    
}