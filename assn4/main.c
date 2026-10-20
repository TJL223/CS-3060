#include <stdio.h>
#include <string.h>
#include <stdlib.h>







// I used AI to help with some syntax, and breaking down the assignment in easier terms, and debugging. I did not copy code from AI. All code is mine, but I did use it to learn C coding concepts, show me examples, and then I used those examples to figure out implementation in my code, along with using Google. I tried to follow the syllabus's policy. 







// struct Frame{
//     int frameNum;
//     int entry1;
//     int entry2;
//     int entry3;
//     int entry4;
//     int entry5;
//     int entry6;
//     int entry7;
//     int entry8;
// };

struct Frame{
    int frameNum;
    int entries[8];
};



int translate(char operationType, int logicalAddress, int numPageTables, struct Frame frame[]){

    int levelOneIndex = (logicalAddress >> 11) & ((1 << 3) - 1);
    int levelTwoIndex = (logicalAddress >> 8) & ((1 << 3) -1);
    int levelThreeIndex = (logicalAddress >> 5) & ((1 << 3) -1);
    int offset = (logicalAddress >> 0) & ((1 << 5) - 1);

    //printf("Level One Index: %d")
    
    for (int i = 0; i < numPageTables; i++){
        
            //printf("%d\n",frame[i].entries[levelOneIndex]);
            //int entry = frame[i].entries[levelOneIndex];
            //int frameNumber1 = (entry >> 5) & ((1 << 14) - 1);

            if(frame[i].frameNum ==0){
                 int entry = frame[i].entries[levelOneIndex];
                 int frameNumber1 = (entry >> 5) & ((1 << 14) - 1);
                 int validBit1 = (entry >> 4) & ((1 << 1) - 1);
                 int readBit = (entry >> 3) & ((1 << 1) -1);
                 int writeBit = (entry >> 2) & ((1 << 1) - 1);
                 int executeBit = (entry >> 1) & ((1<<1) -1);
                 int reserverBit = (entry >> 0) & ((1<<1)-1);
                 char readLetter;
                 char writeLetter;
                 char executeLetter;

                 if (readBit == 1){
                     readLetter = 'R';
                 }
                 else{
                     readLetter = '-';
                 }
                 if (writeBit == 1){
                    writeLetter = 'W';
                 }
                 else{
                    writeLetter = '-';
                 }
                 if (executeBit == 1){
                    executeLetter = 'X';
                 }
                 else{
                    executeLetter = '-';
                 }
                 
                 if(validBit1 == 0){
                     printf("(%c 0x%08x) Page Fault. Entry %d in the table at frame %d is not set valid\n", operationType, logicalAddress, levelOneIndex, frame[i].frameNum);
                    return -1;
                 }
                    for (int j = 0; j < numPageTables; j ++){
                        if (frame[j].frameNum == frameNumber1){
                            //printf("Frame Number %d\n",frame[j].frameNum);
                            int entry2 = frame[j].entries[levelTwoIndex];
                            int validBit2 = (entry2 >> 4) & ((1 << 1) - 1);
                            int frameNumber2 = (entry2 >> 5) & ((1 << 14) - 1);
                            //int validBit1 = (entry2 >> 4) & ((1 << 1) - 1);
                            int readBit2 = (entry2 >> 3) & ((1 << 1) -1);
                            int writeBit2 = (entry2 >> 2) & ((1 << 1) - 1);
                            int executeBit2 = (entry2 >> 1) & ((1<<1) -1);
                            char readLetter2;
                            char writeLetter2;
                            char executeLetter2;

                            if (readBit2 == 1){
                                readLetter2 = 'R';
                            }
                            else{
                                readLetter2 = '-';
                            }
                            if (writeBit2 == 1){
                                writeLetter2 = 'W';
                            }
                            else{
                                writeLetter2 = '-';
                            }
                            if (executeBit2 == 1){
                                executeLetter2 = 'X';
                            }
                            else{
                                executeLetter2 = '-';
                            }
                            if (validBit2 == 0){
                                
                                printf("(%c 0x%08x) Page Fault. Entry %d in the table at frame %d is not set valid\n", operationType, logicalAddress, levelTwoIndex, frame[j].frameNum);
                                return -1;
                            }
                            for (int k = 0; k < numPageTables; k++){
                                if (frame[k].frameNum == frameNumber2){
                                    int entry3 = frame[k].entries[levelThreeIndex];
                                    int validBit3 = (entry3 >> 4) & ((1 << 1) - 1);
                                    int frameNumber3 = (entry3 >> 5) & ((1 << 14) - 1);
                                    int readBit3 = (entry3 >> 3) & ((1 << 1) -1);
                                    int writeBit3 = (entry3 >> 2) & ((1 << 1) - 1);
                                    int executeBit3 = (entry3 >> 1) & ((1<<1) -1);
                                    char readLetter3;
                                    char writeLetter3;
                                    char executeLetter3;

                                    if (readBit3 == 1){
                                        readLetter3 = 'R';
                                    }
                                    else{
                                        readLetter3 = '-';
                                    }
                                    if (writeBit3 == 1){
                                        writeLetter3 = 'W';
                                    }
                                    else{
                                        writeLetter3 = '-';
                                    }
                                    if (executeBit3 == 1){
                                        executeLetter3 = 'X';
                                    }
                                    else{
                                        executeLetter3 = '-';
                                    }
                                    if (validBit3 == 0){
                                         printf("(%c 0x%08x) Page Fault. Entry %d in the table at frame %d is not set valid\n", operationType, logicalAddress, levelThreeIndex, frame[k].frameNum);
                                         return -1;
                                    }
                                    if (operationType == 'X' && readBit3 == 1  && executeBit3 == 1){
                                        int physicalAddress = (frameNumber3 * 32) + offset;
                                        printf("(%c 0x%08x) Success. Physical Address 0x%08x (Frame %d, Access %c%c%c)\n", operationType, logicalAddress, physicalAddress, frameNumber3, readLetter3, writeLetter3, executeLetter3); //AI helped me to understand that 08x can be used as a specifier for converting numbers to hex/ binary
                                        return physicalAddress;
                                    }
                                    else if (operationType == 'R' && readBit3 == 1){
                                        int physicalAddress = (frameNumber3 * 32) + offset;
                                        printf("(%c 0x%08x) Success. Physical Address 0x%08x (Frame %d, Access %c%c%c)\n", operationType, logicalAddress, physicalAddress, frameNumber3, readLetter3, writeLetter3, executeLetter3);
                                        return physicalAddress;
                                    
                                    }else if (operationType == 'W' && writeBit3 == 1){
                                        int physicalAddress = (frameNumber3 * 32) + offset;
                                        printf("(%c 0x%08x) Success. Physical Address 0x%08x (Frame %d, Access %c%c%c)\n", operationType, logicalAddress, physicalAddress, frameNumber3, readLetter3, writeLetter3, executeLetter3);
                                        return physicalAddress;
                                    }
                                    else{
                                        printf("(%c 0x%08x) Page Fault. Illegal access to frame %d due to entry %d in table at frame %d with access %c%c%c\n", operationType, logicalAddress, frameNumber3, levelThreeIndex, frame[k].frameNum, readLetter3, writeLetter3, executeLetter3);
                                        return -1;
                                    }
                                }
                            }

                        }
                    }
                 
                //int entry2 = frame[i].entries[levelTwoIndex];
                //int frameNumber2 = (entry2 >> 5) & ((1 << 14) - 1);
            //}else if (frameNumber2 == frame[i].frameNum){
                //int entry3 = frame[i].entries[levelThreeIndex];
                //int frameNumber23 = (entry3 >> 5) & ((1 << 14) - 1);
            //}
    }
    


    
    //printf("First Frame In Table: %d", frame[entryCount].entries[levelThreeIndex]);
    //printf("\n");

    //printf("%d\n", levelOneIndex);
    //printf("\n");
    //printf("%d\n", levelTwoIndex);
    //printf("\n");
    //printf("%d\n", levelThreeIndex);
    //printf("\n");
    //printf("%d\n", offset);
}

}





int main(int argc, char *argv[]) {
    FILE *fp = stdin;
    int numPageTables; // The number of page tables
    int frameNum;
    int entry1;
    int entry2;
    int entry3;
    int entry4;
    int entry5;
    int entry6;
    int entry7;
    int entry8;
    int numOperations = 0; // operation count
    char operationType;
    int logicalAddress;
    int countOperations = 0;

    struct Frame frame[1000];
    int entryCount = 0;
    int opCount = 0;
    int opCount2 = 0;
    
    if(argc > 1){
        fp = fopen(argv[1], "r");
    }

    if (fp == NULL){
            perror("Failure to open file");
            return -1;
        }
    
    if(fscanf(fp, "%d", &numPageTables) == 1){
        printf("Page Tables: %d\n", numPageTables);
    }
    printf("\n");

    char wordToSkip[1000]; // frame is the word to be skipped, so we can process the proper data
    // while(entryCount < 1000 && (fscanf(fp, "%99s %d%d%d%d%d%d%d%d%d", wordToSkip, &frame[entryCount].frameNum, &frame[entryCount].entry1, &frame[entryCount].entry2, &frame[entryCount].entry3, &frame[entryCount].entry4, &frame[entryCount].entry5, &frame[entryCount].entry6, &frame[entryCount].entry7, &frame[entryCount].entry8) == 10)){
        
    //     if (strcmp(wordToSkip, "frame:") == 0){ // skips the keyword frame
    //         printf("%d %d %d %d %d %d %d %d %d\n", frame[entryCount].frameNum, frame[entryCount].entry1, frame[entryCount].entry2, frame[entryCount].entry3, frame[entryCount].entry4, frame[entryCount].entry5, frame[entryCount].entry6, frame[entryCount].entry7, frame[entryCount].entry8); 
    //         entryCount ++;
    //         //continue;
    //     }
    //     if(fscanf(fp, "%d", &numOperations) == 1){
    //          printf("\n");
    //          //opCount ++;
    //          printf("operation number: %d\n", numOperations);
    //     }
        //     //continue;
        //     //break;
        // }//if (fscanf(fp, "%c%d", &operationType, &logicalAddress) == 2){
        //     //printf("\n");
        //     //opCount2 ++;
        //     //printf("operation type: %c logical address: %d", operationType, logicalAddress);
        // //}
     
     //printf("%d",numOperations);

    //  while(fscanf(fp, "%d", &numOperations) == 1){
    //          printf("\n");
    //          //opCount ++;
    //          printf("operation number: %d\n", numOperations);
    //  }
    //}
    #define COLUMNS 8

    fscanf(fp, "%99s", wordToSkip);
    int i = 0;
    //printf("word to skip %s", wordToSkip);
    fscanf(fp, "%d", &frame[entryCount].frameNum);
    while(strcmp(wordToSkip, "frame:") == 0){
        //if (fscanf(fp, "%d%d%d%d%d%d%d%d%d", &frame[entryCount].frameNum, &frame[entryCount].entry1, &frame[entryCount].entry2, &frame[entryCount].entry3, &frame[entryCount].entry4, &frame[entryCount].entry5, &frame[entryCount].entry6, &frame[entryCount].entry7, &frame[entryCount].entry8) == 9){
        //printf("is this working\n");
        if (fscanf(fp, "%d", &frame[entryCount].entries[i]) == 1){
            //printf("%d", frame[entryCount].entries[i]);
            //printf("\n");
            i++;
            //printf("%d %d %d %d %d %d %d %d %d\n", frame[entryCount].frameNum, frame[entryCount].entry1, frame[entryCount].entry2, frame[entryCount].entry3, frame[entryCount].entry4, frame[entryCount].entry5, frame[entryCount].entry6, frame[entryCount].entry7, frame[entryCount].entry8); 
            
            if(i == COLUMNS){

                entryCount ++;
                i=0;
                fscanf(fp, "%99s", wordToSkip);
                fscanf(fp, "%d", &frame[entryCount].frameNum);

            }
            //printf("\n");
            
        }
        //printf("guess not \n");
        //}
        //fscanf(fp, "%99s", wordToSkip);
    }
    //printf("Entry Count %d\n", entryCount);
            //for (int row = 0 ; row < entryCount; row ++){
                //for (int column = 0; column < 8; column ++){
                    //printf("%d ", frame[row].entries[column]);
                //}
                //printf("\n");
            //}
    int operationNumConverted = atoi(wordToSkip); // converts the token from the last loop into an integer. AI did help me to understand that ATOI was the proper choice. This is because it still thinks the next line being read is an int, and it needs to convert it to an int. I wrote the code myself. 
    numOperations += operationNumConverted;
    //printf("\n");
    //printf("%d", numOperations);
    printf("Assignment 4: MMU Simulator by Trevor Lind\n");

     while(fscanf(fp, " %c%d", &operationType, &logicalAddress) == 2){
        //printf("\n");
        //printf("Operation Type: %c Logical Address: %d\n", operationType, logicalAddress);
        countOperations ++;
        printf("Op#%d", countOperations);
        //continue
        translate(operationType, logicalAddress, numPageTables, frame);
     }
     //translate(operationType, logicalAddress, numPageTables, frame);
    //printf("\nDebug");
    // if(fscanf(fp, "%d", &numOperations) == 1){
    //     printf("operation number: %d\n", numOperations);
    // }
    // I need to use some sort of struct to store the frames
     
    
fclose(fp);
return 0;
}