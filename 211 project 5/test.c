typedef struct Node_struct {
 int values[5];
 int sum;
 int max;
 struct Node_struct* next;
} Node;
int main() {
 Node* myNode = (Node*)malloc(sizeof(Node));
 myNode->next = (Node*)malloc(sizeof(Node));
 myNode->next->next = (Node*)malloc(sizeof(Node));
 myNode->next->next->next = (Node*)malloc(sizeof(Node));
 myNode->next->next = NULL;
 //more code inserted here...
 myNode->values = 25; 
}


 /*LadderNode* myList = NULL; 
    WordNode* myLadder = NULL; 
    insertWordAtFront(&myLadder, startWord); //Prepend w1
    insertLadderAtBack(&myList, myLadder); //myLadder to back of myList

    while(myList != NULL){
        myLadder = popLadderFromFront(&myList); //Pop head from myList to myLadder
        


    }//OUTER WHILE LOOP TO TRAVERSE LINKED LIST
    
    return NULL;*/

    //an empty list of LadderNode structs


     LadderNode* myList = NULL;
    WordNode* myLadder = NULL;
    char bufferWord[100];
    insertWordAtFront(&myLadder, startWord); //Prepend w1
    insertLadderAtBack(&myList, myLadder); //myLadder to back of myList

    while(myList != NULL){
    WordNode* myLadder = popLadderFromFront(&myList); //Pop head from myList to myLadder
        for(int i = 0; i < wordSize; i++){
            strcpy(bufferWord, myLadder->myWord);
            for(int j = 0; j < 26; j++){
                bufferWord[i] = 'a' + j;
                int index = findWord(words, bufferWord, 0, numWords-1);

                if(index != -1 && !usedWord[index]){
                    usedWord[index] = true;
                    if(strcmp(bufferWord, finalWord) == 0){
                        insertWordAtFront(&myLadder,bufferWord);
                        freeLadderList(myList);
                        return myLadder;
                    }
                    else{
                        WordNode* tempLadder = copyLadder(myLadder);
                        insertWordAtFront(&tempLadder, words[index]);
                        insertLadderAtBack(&myList, tempLadder);
                    }
                }
            }
        }
        freeLadder(myLadder);
    }
    freeLadderList(myList);
    return NULL;