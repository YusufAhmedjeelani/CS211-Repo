#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Pattern_struct {
    char* pat;  //string pattern - exs: "hello", "-ell-", "-----"
    int count;  //frequency of pattern in the current word list
    int changes;//number of occurences of new letter in this pattern
} Pattern;

void addWord(char*** words, int* numWords, int* maxWords, char* newWord) {
    if(*numWords >= *maxWords){
        *maxWords *= 2; //Double max words

        char** newArr = (char**)malloc((*maxWords)*sizeof(char*)); //Allocate New memory for new Array

        for(int i = 0; i < *numWords; i++){
            newArr[i] = (*words)[i];
        }//Copies to new array 

        free(*words);
        *words = newArr;
    }//Checks if more storage needs to be allocated 
    (*words)[*numWords] = (char*)malloc((strlen(newWord) + 1) * sizeof(char)); 
    strcpy((*words)[*numWords], newWord); //Put the new word in the words array

    (*numWords)++;

}

int strNumMods(char* str1, char* str2) {
    
    int numMods = 0; //Count the num of differences between strings
    
    while(*str1 != '\0' || *str2 != '\0'){
        if(*str1 != *str2){
            numMods++;
        }//Check against differences and increment counter

        if(*str1 != '\0'){
            str1++;
        }//Check to increment str1

        if(*str2 != '\0'){
            str2++;
        }//Check to increment str2
    }//Loops until one string ends

    return numMods; 
}

int strDiffInd(char* str1, char* str2) {
    
    int charIndex = 0;
    while(*str1 != '\0' && *str2 != '\0' && *str1 == *str2){
        str1++;//Increment str1
        str2++;//Increment str2
        charIndex++;
    }//Loops until one string ends OR there is a char that isnt equal
    return charIndex; 
}

int main(int argc, char* argv[]) {

    printf("Welcome to the (Evil) Word Guessing Game!\n\n");
    
    bool solved = false;
    /*DEFAULT VALUES SET HERE*/
    int wordSize = 5;
    int numGuesses = 26;
    bool statsMode = false;
    bool wordListMode = false;
    bool letterListMode = false;
    bool patternListMode = false;
    bool extensionMode = false; 

    //printf("Num of argc %d\n", argc); // TESTS THE NUMBER OF ARGUEMENTS
    for(int i = 1; i < argc; i++){
        //printf("This arg is %s\n", argv[i]);
        if(strcmp(argv[i], "-n") == 0){
            if (i + 1 < argc){
                wordSize = atoi(argv[i+1]); //Sets WordSize to command value
                if (wordSize <= 1 || wordSize > 29){
                    printf("Invalid word size.\nTerminating program...\n");
                    return 1;
                }//Checks for Sizes that are not valid
                i++;
            }//CHECKS FOR WORDSIZE BEHIND COMMAND
            else{
                printf("Missing value for -n option. \nTerminating program...\n");
                return 1;
            }//No integer behind command
        }//CHECKS THE WORDSIZE

        else if(strcmp(argv[i], "-g") == 0){
            if (i+1 < argc){
                numGuesses = atoi(argv[i+1]);
                if(numGuesses <= 0){
                    printf("Invalid number of guesses.\nTerminating program...\n");
                    return 1;
                }
                i++;
            }//Checks for num of guesses behind command
            else{
                printf("Missing value for -g option. \nTerminating program...\n");
                return 1;
            }
        }//CHECKS THE NUM OF GUESSES

        else if(strcmp(argv[i], "-s") == 0){
            statsMode = true;
        }//CHECKS STATS MODE

        else if(strcmp(argv[i], "-w") == 0){
            wordListMode = true;
        }//CHECKS WORD LIST MODE

        else if(strcmp(argv[i], "-l") == 0){
            letterListMode = true;
        }//CHECKS LETTER LIST MODE

        else if(strcmp(argv[i], "-p") == 0){
            patternListMode = true;
        }//CHECKS PATTERN LIST MODE

        else if(strcmp(argv[i], "-v") == 0){
            statsMode = true;
            wordListMode = true;
            letterListMode = true;
            patternListMode = true;
        }//CHECKS VERBOSE MODE

        else if(strcmp(argv[i], "-x") == 0){
            extensionMode = true;
        }//CHECKS EXTENSION MODE

        else{
            printf("Invalid command-line argument.\nTerminating program...\n");
            return 1;
        }   
    }
    printf("Game Settings:\n");
    printf("  Word Size = %d\n", wordSize);
    printf("  Number of Guesses = %d\n", numGuesses);
    if(statsMode == true){
        printf("  View Stats Mode = ON\n");
    }
    else{
        printf("  View Stats Mode = OFF\n");
    }
    if(wordListMode == true){
        printf("  View Word List Mode = ON\n");
    }
    else{
        printf("  View Word List Mode = OFF\n");
    }
    if(letterListMode == true){
        printf("  View Letter List Mode = ON\n");
    }
    else{
        printf("  View Letter List Mode = OFF\n");
    }
    if(patternListMode == true){
        printf("  View Pattern List Mode = ON\n");
    }
    else{
        printf("  View Pattern List Mode = OFF\n");
    }
    
    int capacity = 4;
    char** wordList = (char**)malloc(capacity*sizeof(char*));
    int numWords = 0; // Number of words in the word list
    int maxLength = 0; // Length of the longest word
    char longestWord[30]; //C string of the longest word in the dictionary;
    int totalWords = 0; // Total number of words in the dictionary

    FILE* file = fopen("dictionary.txt", "r");
    if (file == NULL) {
    }//Checks if dictionary opens

    char buffer[30]; // Assuming Buffer length is 30 chars
    while (fgets(buffer, sizeof(buffer), file)) {
        int len = strlen(buffer);
        if (buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }//Checks and Removes all newlines

        totalWords++;

        if (strlen(buffer) == wordSize) {
            addWord(&wordList, &numWords, &capacity, buffer );
        }//Checks and finds same size words

        if (strlen(buffer) > maxLength) {
                maxLength = strlen(buffer);
                strcpy(longestWord, buffer);
        }//Checks for new word with max length
    }//While loop traverses thru dictionary file 

    fclose(file);

    if (statsMode) {
        printf("The dictionary contains %d words total.\n", totalWords-1);
        printf("The longest word %s has %d chars.\n",longestWord, maxLength);
        printf("The dictionary contains %d words of length %d.\n", numWords, wordSize);
        printf("Max size of the dynamic words array is %d.\n", capacity);
        printf("Words of length %d:\n", wordSize);
        if(numWords == 0){
            printf("Dictionary has no words of length %d.\n", wordSize);
            printf("Terminating program...\n");
            return 1;
        }//Checks for dictionary contents
        else{
            for (int i = 0; i < numWords; i++) {
                printf("  %s\n", wordList[i]);
            }
        }//Prints dictionary contents0
    }//Checks to print stats

    //printf("--------------THIS IS A TEST FOR TASKS 5 and 6-----------------\n");
    //printf("task 6 sample %d\n", strDiffInd("magic", "darkmagic"));


    //-------------------------------------------------------------------
    // TODO - Task VII: play the game; repeatedly...
    //           - Input a character from user as their guess; 
    //             if guess is not a lower case letter OR has been 
    //             previously guessed, input another character.
    //           - Build a dynamic array of unique Pattern structs, 
    //             where each Pattern contains a heap-allocated C-string
    //             representing the current status of the final word, 
    //             with a '-' for each unsettled character; for each word
    //             in the current word list, produce an updated pattern  
    //             by replacing '-'s with current letter guess wherever 
    //             that letter appears in the word, and either appending 
    //             it as a new Pattern if it is unique in the array of 
    //             Patterns, OR incrementing the count subitem for the
    //             appropriate Pattern. The array of Patterns should 
    //             dynamically grow, beginning with maximum size 4, 
    //             doubling whenever more space is needed.
    //           - Find the most common pattern in the current word list 
    //             and update the final word pattern;
    //             i.e. find the Pattern in the array that has the 
    //             highest count subitem. Break ties as follows: 
    //                + for two Patterns with the same count, select the 
    //                  one with fewer occurences of the guessed letter;
    //                  i.e. smaller changes subitem
    //                + for two Patterns with the same count & changes,
    //                  select the one where the fist occurrence of the 
    //                  guessed letter is earlier in the word
    //           - Report to the user whether their guessed letter is in 
    //             the final word or not. End the game if the user has 
    //             used all of the allowed guesses or has solved the 
    //             final word. Otherwise, repeat the process by inputting 
    //             another letter from the user.
    //           - Throughout the game, produce print statements matching 
    //             the format of the sample outputs; only printing the 
    //             statistics [-s], word list [-w], letter list [-l], and 
    //             pattern list [-p] if the proper command-line flags are 
    //             turned ON;
    //-------------------------------------------------------------------
    
    //Loop/Printing variables
    bool guessLets[26] = {false};
    char lastChar[26];
    //Bool solved false is already declared
    char input = 'a';
    //Board/line variables

    char finalWord[wordSize];
    char* currPat;
    int numPat = 0;
    int maxPat = 4;
    char tempPat[wordSize + 1];
    bool PatCMP = false;



    for(int i = 0; i < wordSize; i++){
        finalWord[i] = '-';
    }
    finalWord[wordSize] = '\0';
    

    while(input != '#' && numGuesses > 0){

        Pattern* PatList = (Pattern*)malloc(capacity * sizeof(Pattern));//THE DYNAMIC ARRAY 

        for(int i = 0; i < maxPat; i++){
        PatList[i].pat = NULL;
        PatList[i].count = 0;
        PatList[i].changes = 0;

        }//Initalize pattern values

        printf("Number of guesses remaining: %d\n", numGuesses);
        printf("Guess a letter(# to end game): ");
        scanf(" %c", &input);
        int letIndex = input - 'a';
        if(input == '#'){
            printf("Terminating program...\n");
            return 0;
        }//Checks for the terminating #
        else if(input < 'a' || input > 'z'){
            printf("Invalid letter...\n");
        }//Checks for uppercase

        else if(guessLets[letIndex] == true){
            printf("Letter previously guessed...\n");
        }//Checks for previously entered letter

        else{
            numGuesses--;
            guessLets[letIndex] = true;
            lastChar[letIndex] = input;
            if(letterListMode){
                printf("Previously guessed letters: ");
                for(int i = 0; i < 26; i++){
                    if(guessLets[i] == true){
                        printf(" %c", lastChar[i]);
                    }
                }
                printf("\n");
                //printf("The word looks like %s,\n", finalWord); //DEBUGGING STATEMENT 
            }//Prints out letter list mode letters
            
            for(int i = 0; i < numWords; i++){
                //char* tempPtrWORD = wordList[i];

                for(int j = 0; j < strlen(wordList[i]); j++){
                    //printf("this is word j  %c ", tempPtrWORD[j]);
                    //printf("\n");
                    
                    if((wordList[i])[j] == input){
                       tempPat[j] = input; //Sets the temporary pattern to input
                        numPat++;

                    }//Checks if any words had the input char
                    else{
                        tempPat[j] = '-';
                    }
                    //Now you have an array for the word that looks like eg: "-oo-"
                }//Loops through the word


                for(int j = 0; j < numPat; j++){
                    if( PatList[i].pat != NULL){
                        if(strcmp(tempPat, PatList[i].pat) == 0){
                            PatCMP  = true;
                            PatList[j].count++;
                            break;

                        }//Checks the the current against the patterns in the dynamic array to see if they are equal

                    }//ERROR Check

                    if(!PatCMP){
                        if((numPat + 1) > maxPat){
                            maxPat *= 2;
                            PatList = realloc(PatList, maxPat * sizeof(Pattern));
                            //strcpy(PatList[numPat-1].pat, tempPat);
                            PatList[numPat].pat = tempPat;
                            PatList[numPat].count = 1;
                            PatList[numPat].changes = numPat;
                            numPat++;
                        }//Check for patterns do not have space in dynamic array
                    
                    }//The pattern does not exist in dynamic array

 


                }//Goes through all the different patterns

            }//Goes through all the words in the wordsList
                
            Pattern mostComPat = PatList[0];

            for(int i = 1; i < numPat; i++){
                if(PatList[i].count > mostComPat.count ){
                    mostComPat = PatList[i];
                }
                else if ((PatList[i].count == mostComPat.count && PatList[i].changes < mostComPat.changes)){
                    mostComPat = PatList[i];
                }//
                // else if(PatList[i].count == mostComPat.count && PatList[i].changes == mostComPat.changes && strDiffInd(PatList[i].pat, mostComPat.pat) < 0){
                //     mostComPat = PatList[i];
                // }
            // printf("The temp pattern is %s\n", mostComPat.pat);
            }//Loops through the dynamic array
        }//If the char is a valid entry (The ELSE branch)
    }//While loop


    

    
    //-------------------------------------------------------------------
    // TODO - Task VIII:free all heap-allocated memory to avoid potential 
    //                  memory leaks. Since the word size for each game 
    //                  play is a command-line argument, any array whose 
    //                  size depends on the word size should be 
    //                  dynamically heap-allocated, and thus must be 
    //                  tracked and freed
    //-------------------------------------------------------------------
    for (int i = 0; i < numWords; i++) {
        free(wordList[i]);
    }   
    free(wordList);

    
    
    return 0;
}