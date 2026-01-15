/* Yusuf Ahmedjeelani
CS 211 Fall 2023
Professor Reckinger*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

typedef struct WordNode_struct {
    char* myWord;
    struct WordNode_struct* next; 
} WordNode;

typedef struct LadderNode_struct {
    WordNode* topWord;
    struct LadderNode_struct* next; 
} LadderNode;

int countWordsOfLength(char* filename, int wordSize) { 
    int wordCount = 0;//Counter 
    char tempWord[250];
    FILE* data = fopen(filename, "r"); //Opens file
    if(data == NULL){
        return -1;
    }//Check that file opens

    while(!feof(data)){
        fscanf(data, "%s", tempWord);
        if(strlen(tempWord) == wordSize){
            wordCount++;
        }//Check proper word size
    }//Loop through dictionary
    fclose(data);
    return wordCount;

}

bool buildWordArray(char* filename, char** words, int numWords, int wordSize) { ;
    char tempWord[200];
    int index = 0;
    FILE* data = fopen(filename, "r");
    if(data == NULL){
        return false;
    }//Error checking
    while(!feof(data)){
        fscanf(data, "%s", tempWord);
        if(strlen(tempWord) == wordSize){
            strcpy(words[index],tempWord);
            index++;
        }//Add words to the list
    }//Loop through dictionary
    fclose(data);

    if(index != numWords){
    return false;
    }//Check num of words read

    return true;
}

int findWord(char** words, char* aWord, int loInd, int hiInd) { 
    int cmp = 0;
    int mid = 0;
    while (loInd <= hiInd) {
        mid = loInd + (hiInd - loInd) / 2; //Calculate the middle index
        cmp = strcmp(aWord, words[mid]); //Compare target word with word at middle index
        if (cmp == 0) {
            return mid;
        }//Word found at middle index, return index
        else if (cmp < 0) {
            hiInd = mid - 1;
        }// Word is left half of array
        else {
            loInd = mid + 1;
        }//Word is in right half of array
    }//Compares between two indexes
    return -1; //Word was not found
}

void freeWords(char** words, int numWords) {
    for(int i = 0; i < numWords; i++){
            free(words[i]);//Frees memory associated with each word
        }//Loops through all words
        free(words);//Frees memory for the array
}

void insertWordAtFront(WordNode** ladder, char* newWord) {
    WordNode* frontNode = (WordNode*)malloc(sizeof(WordNode)); //Malloc space for new front
    frontNode->myWord = newWord;
    frontNode->next = *ladder;
    *ladder = frontNode; //Set new head to frontNode
}

int getLadderHeight(WordNode* ladder) {
    int height = 0;
    WordNode* curr = ladder;
    while(curr != NULL){
        height++;
        curr = curr->next;
    }//Traverse through list
    return height;
}

WordNode* copyLadder(WordNode* ladder) {
    if(ladder == NULL){
        return NULL;
    }//Error checking
    WordNode* LadderCopy = (WordNode*)malloc(sizeof(WordNode));//Allocate memory for ladder
    LadderCopy->myWord = ladder->myWord;
    LadderCopy->next = NULL;

    WordNode* currentNode = ladder; //Is the ladder we are copying
    WordNode* NodeCopy = LadderCopy;

    while(currentNode->next != NULL){
        currentNode = currentNode->next;
        WordNode* newNodeCopy = (WordNode*)malloc(sizeof(WordNode)); //Allocate memory for each node
        newNodeCopy->myWord = currentNode->myWord; //Copy word
        newNodeCopy->next = NULL;
        NodeCopy->next = newNodeCopy; //Link copy nodes 
        NodeCopy = newNodeCopy;
    }//Traverse through the list
    return LadderCopy;
}

void freeLadder(WordNode* ladder) {
    WordNode* curr = ladder;
    while(curr != NULL){
        WordNode* temp = curr;
        curr = curr->next;
        free(temp);//Free each node
    }//Traverse list
}

void insertLadderAtBack(LadderNode** list, WordNode* newLadder) {
    LadderNode* currNode = (LadderNode*)malloc(sizeof(LadderNode)); //Allocate space for node
    currNode->topWord = newLadder;
    currNode->next = NULL;
    if(*list == NULL){
        *list = currNode;
    }//If the list is empty make the node at the head
    else{ 
        LadderNode* currentNode = *list;
        while(currentNode->next != NULL){
            currentNode = currentNode->next;
        }//Traverse list
        currentNode->next = currNode;
    }
}

WordNode* popLadderFromFront(LadderNode** list) {
    if(*list == NULL){
        return NULL;
    }//Check if list is empty
    LadderNode* front = *list;
    *list = front->next; 
    WordNode* head = front->topWord; 
    free(front); 
    return head; 
}

void freeLadderList(LadderNode* myList) {
    while (myList != NULL) {
        LadderNode* currNode = myList;
        myList = myList-> next;
        freeLadder(currNode->topWord); //Free word 
        free(currNode);//Free node
    }//Loop through list
}

WordNode* findShortestWordLadder(   char** words, 
                                    bool* usedWord, 
                                    int numWords, 
                                    int wordSize, 
                                    char* startWord, 
                                    char* finalWord ) {
    LadderNode* myList = NULL;
    WordNode* myLadder = NULL;
    char bufferWord[100];
    insertWordAtFront(&myLadder, startWord);
    insertLadderAtBack(&myList, myLadder);

    while(myList != NULL){
        WordNode* myNode = popLadderFromFront(&myList);
        for(int i = 0; i < wordSize; i++){
            strcpy(bufferWord, myNode->myWord);
            for(int j = 0; j < 26; j++){
                bufferWord[i] = 'a' + j;
                int wordIndex = findWord(words, bufferWord, 0, numWords-1);
                if(wordIndex != -1 && !usedWord[wordIndex]){
                    usedWord[wordIndex] = true; 
                    if(strcmp(bufferWord, finalWord) == 0){
                        insertWordAtFront(&myNode,bufferWord); 
                        freeLadderList(myList); 
                        return myNode; 
                    } //Finds final word and returns completed ladde
                    else{
                        WordNode* anotherLadder = copyLadder(myNode);
                        insertWordAtFront(&anotherLadder, words[wordIndex]);
                        insertLadderAtBack(&myList, anotherLadder);
                    }//Continues ladder and adds word to bacl
                }//Checks for if letter has been used-
            }//Loops through alphabet
        }//Loop though word neighbors
        freeLadder(myNode);
    }//Traverse while loop
    freeLadderList(myList);
    return NULL;
}

// interactive user-input to set a word; 
//  ensures sure the word is in the dictionary word array
void setWord(char** words, int numWords, int wordSize, char* aWord) {
    bool valid = false;
    printf("  Enter a %d-letter word: ", wordSize);
    int count = 0;
    while (!valid) {
        scanf("%s",aWord);
        count++;
        valid = (strlen(aWord) == wordSize);
        if (valid) {
            int wordInd = findWord(words, aWord, 0, numWords-1);
            if (wordInd < 0) {
                valid = false;
                printf("    Entered word %s is not in the dictionary.\n",aWord);
                printf("  Enter a %d-letter word: ", wordSize); 
            }
        } else {
            printf("    Entered word %s is not a valid %d-letter word.\n",aWord,wordSize);
            printf("  Enter a %d-letter word: ", wordSize);
        }
        if (!valid && count >= 5) { //too many tries, picking random word
            printf("\n");
            printf("  Picking a random word for you...\n");
            strcpy(aWord,words[rand()%numWords]);
            printf("  Your word is: %s\n",aWord);
            valid = true;
        }
    }
}

// helpful debugging function to print a single Ladder
void printLadder(WordNode* ladder) {
    WordNode* currNode = ladder;
    while (currNode != NULL) {
        printf("\t\t\t%s\n",currNode->myWord);
        currNode = currNode->next;
    }
}

// helpful debugging function to print the entire list of Ladders
void printList(LadderNode* list) {
    printf("\n");
    printf("Printing the full list of ladders:\n");
    LadderNode* currList = list;
    while (currList != NULL) {
        printf("  Printing a ladder:\n");
        printLadder(currList->topWord);
        currList = currList->next;
    }
    printf("\n");
}

int main() {
    srand((int)time(0));
    
    printf("\nWelcome to the CS 211 Word Ladder Generator!\n\n");

    // set word length using interactive user-input
    int wordSize;
    printf("Enter the word size for the ladder: ");
    scanf("%d",&wordSize);
    printf("\n");

    printf("This program will make the shortest possible\n"); 
    printf("word ladder between two %d-letter words.\n\n",wordSize);
    
    // interactive user-input sets the dictionary file;
    //  check that file exists; if not, user enters another file
    //  if file exists, count #words of desired length [wordSize]
    char dict[100];
    printf("Enter filename for dictionary: ");
    scanf("%s", dict);
    printf("\n");
    int numWords = countWordsOfLength(dict,wordSize);
    while (numWords < 0) {
        printf("  Dictionary %s not found...\n",dict);
        printf("Enter filename for dictionary: ");
        scanf("%s", dict);
        printf("\n");
        numWords = countWordsOfLength(dict,wordSize);
    }
    
    // allocate heap memory for the word array; only words with desired length
    char** words = (char**)malloc(numWords*sizeof(char*));
    for (int i = 0; i < numWords; ++i) {
        words[i] = (char*)malloc((wordSize+1)*sizeof(char));
    }

    // end program if file does not have at least two words of desired length
    if (numWords < 2) {
        printf("  Dictionary %s contains insufficient %d-letter words...\n",dict,wordSize);
        printf("Terminating program...\n");
        return -1;
    }
    
    // [usedWord] bool array has same size as word array [words];
    //  all elements initialized to [false];
    //  later, usedWord[i] will be set to [true] whenever 
    //      words[i] is added to ANY partial word ladder;
    //      before adding words[i] to another word ladder,
    //      check for previous usage with usedWord[i] 
    bool* usedWord = (bool*)malloc(numWords*sizeof(bool));
    for (int i = 0; i < numWords; ++i) {
        usedWord[i] = false;
    }
    
    // build word array (only words with desired length) from dictionary file
    printf("Building array of %d-letter words... ", wordSize); 
    bool status = buildWordArray(dict,words,numWords,wordSize);
    if (!status) {
        printf("  ERROR in building word array.\n");
        printf("  File not found or incorrect number of %d-letter words.\n",wordSize);
        printf("Terminating program...\n");
        return -1;
    }
    printf("Done!\n"); 

    // set the two ends of the word ladder using interactive user-input
    //  make sure start and final words are in the word array, 
    //  have the correct length (implicit by checking word array), AND
    //  that the two words are not the same
    char startWord[30];
    char finalWord[30];
    printf("Setting the start %d-letter word... \n", wordSize);
    setWord(words, numWords, wordSize, startWord);
    printf("\n");
    printf("Setting the final %d-letter word... \n", wordSize);
    setWord(words, numWords, wordSize, finalWord);
    while (strcmp(finalWord,startWord) == 0) {
        printf("  The final word cannot be the same as the start word (%s).\n",startWord);
        printf("Setting the final %d-letter word... \n", wordSize);
        setWord(words, numWords, wordSize, finalWord);
    }
    printf("\n");

    // run the algorithm to find the shortest word ladder
    WordNode* myLadder = findShortestWordLadder(words, usedWord, numWords, wordSize, startWord, finalWord);

    // display word ladder and its height if one was found
    if (myLadder == NULL) {
        printf("There is no possible word ladder from %s to %s\n",startWord,finalWord);    
    } else {
        printf("Shortest Word Ladder found!\n");
        printLadder(myLadder);
    }
    printf("Word Ladder height = %d\n",getLadderHeight(myLadder));
    
    // free the heap-allocated memory for the shortest ladder
    freeLadder(myLadder);
    // free the heap-allocated memory for the words array
    freeWords(words,numWords);
    free(usedWord);
    
    return 0;
}
